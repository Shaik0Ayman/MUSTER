# SPDX-License-Identifier: GPL-3.0-only
# Copyright (c) 2026 The Muster contributors
"""One test per bug found in the toolchain audit; each failed before its fix."""
import io
import json
import re
import shutil
import socket
import subprocess
import sys
import threading
import time
import types
import urllib.error
import urllib.request

import pytest

import conftest
from conftest import BOARDS, FIRMWARE_SRC, ROOT, SOURCE
from muster_cli import codegen, dashboard, pio
from muster_cli import pipeline as P
from muster_cli import telemetry as T
from muster_cli.analyze import analyze_file
from muster_cli.cli import main
from muster_cli.mcp_server import Server, call_tool, serve
from muster_cli.partition import baseline_partition
from muster_cli.validate import validate
from muster_cli.wiring import build_wiring

K = "MUSTER_TASK(cost = 1)\n"
MOD = "MUSTER_MODULE(ram = 1)\nint8_t m1(uint8_t event) { return (int8_t)event; }\n"


def esp(*ids):
    return "".join(f"  - {{id: {i}, type: esp32-s3-devkitc-1}}\n" for i in ids)


@pytest.fixture
def inventory(tmp_path):
    def write(text, name="boards.yaml"):
        p = tmp_path / name
        p.write_text(text, encoding="utf-8")
        return p
    return write


@pytest.fixture
def one_board(inventory):
    return inventory("boards:\n" + esp("lead"))


def problems(analysis, boards_file, lead=None):
    inv = P.load_inventory(boards_file)
    plan = baseline_partition(analysis, inv)
    if lead:
        plan["lead"] = lead
    return " | ".join(validate(plan, analysis, inv)[0])


# ---------------------------------------------------------------- analyser
def test_missing_include_never_writes_outside_the_temp_dir(tmp_path, monkeypatch):
    import tempfile
    tmp = tmp_path / "t"
    (tmp_path / "sk").mkdir()
    tmp.mkdir()
    monkeypatch.setattr(tempfile, "tempdir", str(tmp))
    absolute = tmp_path / "absolute.h"
    src = tmp_path / "sk" / "main.cpp"
    src.write_text('#include <Arduino.h>\n#include "../../escaped/foo.h"\n'
                   f'#include "{absolute.as_posix()}"\n' + K + "void f() {}\n")
    seen = set()
    real = type(tmp).write_text

    def spy(self, *a, **k):
        seen.add(self.resolve())
        return real(self, *a, **k)
    monkeypatch.setattr(type(tmp), "write_text", spy)
    assert [t["name"] for t in analyze_file(src)["tasks"]] == ["f"]
    assert not absolute.exists()
    for p in seen:                     # every stub lives in the TemporaryDirectory
        assert len(p.relative_to(tmp.resolve()).parts) >= 2, p
        assert "escaped" != p.relative_to(tmp.resolve()).parts[0]


def test_include_that_is_both_file_and_directory(analyse_text):
    a = analyse_text("#include <Eigen>\n#include <Eigen/Dense>\n" + K + "void f() {}\n")
    assert [t["name"] for t in a["tasks"]] == ["f"]


def test_headers_missing_from_local_headers_are_stubbed(tmp_path, analyse_text):
    (tmp_path / "loc.h").write_text("#include <Wire.h>\n" + K + "void f() {}\n")
    a = analyse_text('#include "loc.h"\n')
    assert a["diagnostics"] == [] and "Wire.h" in a["stubbed_headers"]


@pytest.mark.parametrize("struct, expect", [
    ("struct S { uint8_t k; union { float f; uint32_t u; }; };", "unnamed"),
    ("struct S { uint8_t k; struct { float f; }; };", "unnamed"),
    ("class S { float x; public: float g() { return x; } };", "not public"),
    ("struct S { const float x; };", "const"),
    ("struct S { float x; S(float a) : x(a) {} };", "default constructor"),
    ("struct S;", "not defined"),
])
def test_structs_that_cannot_be_encoded_are_errors(analyse_text, struct, expect):
    errors = analyse_text(struct + "\n" + K + "void f(S s) {}\n")["tasks"][0]["errors"]
    assert any(expect in e for e in errors), errors


def test_tasks_in_extern_c_are_found_and_glue_goes_after_the_block(analyse_text):
    a = analyse_text('extern "C" {\n' + K + "void f() {}\n}\nnamespace n {\n" + K +
                     "void g() {}\n\n}\n")
    assert [t["name"] for t in a["tasks"]] == ["f", "g"]
    assert a["insert_line"] == 10                      # the closing brace of n


def test_header_outside_the_sketch_directory_is_reported(tmp_path):
    (tmp_path / "up.h").write_text(K + "void lost() {}\n")
    (tmp_path / "sk").mkdir()
    src = tmp_path / "sk" / "main.cpp"
    src.write_text('#include <Arduino.h>\n#include "../up.h"\n' + K + "void f() {}\n")
    a = analyze_file(src)
    assert [t["name"] for t in a["tasks"]] == ["f"]
    assert len(a["diagnostics"]) == 1 and "not copied" in a["diagnostics"][0]


def test_globals_reached_through_helpers_and_static_members(analyse_text):
    a = analyse_text("int g_count;\nvoid bump() { g_count++; }\nvoid deep() { bump(); deep(); }\n"
                     "struct C { static int total; };\nint C::total;\n"
                     + K + "void f() { deep(); }\n" + K + "void h() { C::total++; }\n")
    assert [t["globals_touched"] for t in a["tasks"]] == [["g_count"], ["total"]]


def test_serial_is_not_shared_memory(analyse_text):
    a = analyse_text(K + "void f() { Serial.println(1); }\n")
    assert a["tasks"][0]["globals_touched"] == []


def test_unnamed_parameter_does_not_clash_with_arg0(analyse_text):
    t = analyse_text(K + "void f(uint8_t, uint8_t arg0) {}\n")["tasks"][0]
    assert len({p["name"] for p in t["param_list"]}) == 2


# ---------------------------------------------------------------- names in generated C++
@pytest.mark.parametrize("body, expect", [
    (K + "void foo() {}\n" + K + "void Foo() {}\n", "MUSTER_TASK_ID_FOO"),
    (K + "void go() {}\n" + K + "void go_async() {}\n", "muster_go_async"),
    (K + "void go() {}\n" + K + "void go_result() {}\n", "muster_go_result"),
    (K + "void f(uint8_t f) {}\n", "parameter 'f'"),
    ("struct V { float x; };\n" + K + "V f(float V) { return {V}; }\n", "parameter 'V'"),
    (K + "void f(uint8_t muster_rt) {}\n", "parameter 'muster_rt'"),
    ("MUSTER_MODULE(ram = 1)\nint8_t led(uint8_t e) { return e; }\n"
     "MUSTER_MODULE(ram = 1)\nint8_t LED(uint8_t e) { return e; }\n", "MUSTER_MODULE_ID_LED"),
])
def test_generated_name_collisions_are_rejected(analyse_text, one_board, body, expect):
    assert expect in problems(analyse_text(body), one_board)


def test_reserved_covers_the_runtime_api(analyse_text, one_board):
    api = set()
    for h in pio.RUNTIME_HEADERS:
        text = (FIRMWARE_SRC / h).read_text(encoding="utf-8")
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
        api |= set(re.findall(r"\bmuster_([a-z]\w*[a-z0-9])\b", text))
    glue = re.sub(r'"[^"\n]*"', "", codegen.generate_header(analyse_text(MOD)))
    api |= set(re.findall(r"\bmuster_(\w+)\b", glue))
    api = {n for n in api if not n.startswith("link_")}
    assert api - codegen.RESERVED == set()
    assert "rename it" in problems(analyse_text(K + "void telemetry_frame() {}\n"), one_board)


# ---------------------------------------------------------------- inventory and plan
@pytest.mark.parametrize("text, expect", [
    ("boards: [\n", "not valid YAML"),
    ("- just\n- a list\n", "expected a 'boards:' list"),
    ("boards:\n  - {id: 1, type: nanoatmega328}\n", "'id'"),
    ("boards:\n  - {id: 'a b', type: nanoatmega328}\n", "'id'"),
    ("boards:\n  - {id: \"a]\\nx = 1\", type: nanoatmega328}\n", "'id'"),
    ("boards:\n  - {id: a, type: [nanoatmega328]}\n", "unknown board type"),
    ("boards:\n  - {id: a, type: nanoatmega328, port: \"COM1\\nupload_protocol = x\"}\n", "'port'"),
    ("shared_images: 'false'\nboards:\n  - {id: a, type: nanoatmega328}\n", "shared_images"),
])
def test_bad_inventories_are_clean_errors(inventory, text, expect):
    with pytest.raises(P.MusterError, match=re.escape(expect)):
        P.load_inventory(inventory(text))


def test_files_in_the_wrong_encoding_are_clean_errors(tmp_path):
    bad = tmp_path / "x.cpp"
    bad.write_bytes(b"// 25 \xb0C\n")
    for call in (lambda: P.analyse(bad), lambda: P.load_inventory(bad)):
        with pytest.raises(P.MusterError, match="UTF-8"):
            call()
    for content in (b"\xff\xfe{\x00}\x00", b"[]", b'"x"'):
        f = tmp_path / "plan.json"
        f.write_bytes(content)
        with pytest.raises(SystemExit, match="plan"):
            main(["plan", str(BOARDS), str(SOURCE), "--plan", str(f), "--no-wiring",
                  "--out", str(tmp_path / "o")])


@pytest.mark.parametrize("ids, shared", [(("a-b", "a_b"), False), (("n", "N"), False),
                                         (("lead", "w", "esp32_s3_devkitc_1"), True)])
def test_boards_that_share_an_env_name_are_rejected(analyse_text, inventory, ids, shared):
    text = f"shared_images: {str(shared).lower()}\nboards:\n" + esp(*ids)
    if shared:                         # a fixed-ID board named like the shared image's env
        text = text.replace("{id: esp32_s3_devkitc_1, type: esp32-s3-devkitc-1}",
                            "{id: esp32_s3_devkitc_1, type: nanoatmega328}")
    assert "PlatformIO env" in problems(analyse_text(K + "void f() {}\n"), inventory(text))


def test_lead_must_be_a_string_and_does_not_crash(analyse_text, one_board):
    a, inv = analyse_text(K + "void f() {}\n"), P.load_inventory(one_board)
    plan = dict(baseline_partition(a, inv), lead=["lead"])
    assert "must be a board ID" in " ".join(validate(plan, a, inv)[0])


def test_a_lead_that_cannot_assign_modules_is_rejected(analyse_text, inventory):
    f = inventory("boards:\n  - {id: nano, type: nanoatmega328}\n" + esp("e"))
    assert "cannot assign modules" in problems(analyse_text(MOD), f, lead="nano")
    assert problems(analyse_text(MOD), f, lead="e") == ""


# ---------------------------------------------------------------- generation
def make(boards, source, out):
    return P.make(P.baseline(boards, source), boards, source, out, wiring=False)


def test_generation_never_overwrites_the_users_sketch_or_project(tmp_path, one_board):
    proj = tmp_path / "proj"
    (proj / "src").mkdir(parents=True)
    src = proj / "src" / "main.cpp"
    text = "#include <Arduino.h>\n" + K + "void f() {}\n"
    src.write_text(text)
    with pytest.raises(P.MusterError, match="overwrite"):
        make(one_board, src, proj)
    assert src.read_text() == text and not (proj / "plan.json").exists()

    other = tmp_path / "main.cpp"
    other.write_text(text)
    with pytest.raises(P.MusterError, match="overwrite"):   # someone else's src/main.cpp
        make(one_board, other, proj)
    src.unlink()
    (proj / "platformio.ini").write_text("[env:mine]\n")
    with pytest.raises(P.MusterError, match="overwrite"):
        make(one_board, other, proj)
    assert (proj / "platformio.ini").read_text() == "[env:mine]\n"


def test_a_second_sketch_replaces_the_first_in_the_same_project(tmp_path, one_board):
    out = tmp_path / "out"
    for name in ("one.cpp", "two.cpp"):
        (tmp_path / name).write_text("#include <Arduino.h>\n" + K + "void f() {}\n")
        make(one_board, tmp_path / name, out)
    assert sorted(p.name for p in (out / "src").glob("*.cpp")) == ["muster_runtime.cpp", "two.cpp"]


def test_a_sketch_named_like_the_runtime_unit_is_rejected(tmp_path, one_board):
    src = tmp_path / "muster_runtime.cpp"
    src.write_text("#include <Arduino.h>\n" + K + "void f() {}\n")
    with pytest.raises(P.MusterError, match="rename"):
        make(one_board, src, tmp_path / "out")


def test_bom_and_odd_line_breaks_survive_generation(tmp_path, one_board):
    src = tmp_path / "main.cpp"
    src.write_text("\ufeff#include <Servo.h>\n// form\x0cfeed and \u2028 separator\n"
                   + K + "void f() {}\nvoid setup() {}\n", encoding="utf-8")
    a = P.analyse(src)
    assert a["stubbed_headers"] == ["Servo.h"] and a["diagnostics"] == []
    make(one_board, src, tmp_path / "out")
    lines = (tmp_path / "out" / "src" / "main.cpp").read_text(encoding="utf-8").split("\n")
    assert lines[1] == "#include <Servo.h>"
    assert lines[2] == "// form\x0cfeed and \u2028 separator"
    assert lines[4] == "void f() {}" and "muster_gen.h" in lines[6]


def test_awkward_but_valid_sketch_compiles(tmp_path, one_board):
    from test_codegen import ARDUINO_STUB
    cxx = conftest.host_cxx()
    if cxx is None:
        conftest.no_host_cxx()
    src = tmp_path / "sk" / "main.cpp"
    src.parent.mkdir()
    src.write_text("#include <Arduino.h>\nnamespace geo { struct P { int16_t m[2][3]; bool on; };\n"
                   + K + "P flip(const P p, uint8_t) { P q = p; q.on = !p.on; return q; }\n}\n"
                   'extern "C" {\n' + K + "int16_t neg(int16_t v) { return (int16_t)-v; }\n}\n"
                   "namespace mods {\nMUSTER_MODULE(ram = 1)\n"
                   "int8_t blink(uint8_t event) { return (int8_t)event; }\n}\n"
                   "void setup() { Serial.begin(115200); }\n")
    out = tmp_path / "out"
    r = make(one_board, src, out)
    assert r["ok"], r["errors"]
    (tmp_path / "Arduino.h").write_text(ARDUINO_STUB)
    (tmp_path / "h.cpp").write_text(
        '#define MUSTER_IMPLEMENTATION\n#include "main.cpp"\n#include "muster_link_loopback.h"\n'
        "static lb_bus bus; static lb_ctx ctx; static muster_link lk;\n"
        "muster_link *muster_gen_external_link(void) { lb_attach(&bus, &ctx, &lk, 0, 8, 500); return &lk; }\n"
        "int main() {\n    if (muster_setup()) return 1;\n    muster_loop();\n"
        "    geo::P p = {{{1, 2, 3}, {4, 5, -6}}, false}, q; int16_t v = 0;\n"
        "    if (muster_flip(p, 1, &q) != MUSTER_OK || q.m[1][2] != -6 || !q.on) return 2;\n"
        "    return muster_neg(5, &v) == MUSTER_OK && v == -5 ? 0 : 3;\n}\n")
    c = cxx(tmp_path, ["c++", "-std=c++11", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
                       "-I", str(tmp_path), "-I", str(out / "src"), "-I", str(out / "include"),
                       "-I", str(FIRMWARE_SRC), "-DMUSTER_NODE_ID=0", "-DMUSTER_LEAD=1",
                       "-DMUSTER_RESIDENT_MASK=0x3ul", "-DMUSTER_GEN_CORES=2",
                       "-DMUSTER_GEN_RAM_KB=512", "-DMUSTER_GEN_CLOCK_MHZ=240",
                       "-DMUSTER_GEN_FLAGS=1", "-DMUSTER_GEN_LINK_EXTERNAL",
                       "-DMUSTER_MODULE_MASK=0x1", "-DMUSTER_MODULE_COUNT_BLINK=1",
                       str(tmp_path / "h.cpp"), "-o", "h"])
    assert c.returncode == 0, c.stdout + c.stderr
    assert cxx(tmp_path, ["./h"]).returncode == 0


def test_wiring_survives_boards_named_like_its_own_parts(tmp_path, inventory):
    inv = P.load_inventory(inventory("boards:\n" + esp("T1", "R_A", "CAN1")))
    build_wiring(inv, P.load_db(), tmp_path)
    import yaml
    doc = yaml.safe_load((tmp_path / "wiring.yaml").read_text(encoding="utf-8"))
    assert len(doc["connectors"]) == 3 + 3 + 2
    assert not set(doc["connectors"]) & set(doc["cables"])
    assert doc["connectors"]["T1"]["subtype"] == "T1"


# ---------------------------------------------------------------- running pio
@pytest.fixture
def fake_pio(monkeypatch):
    """Runs `python -c code` instead of pio."""
    def install(code):
        real = subprocess.run
        monkeypatch.setattr(pio, "find_pio", lambda: "pio")
        monkeypatch.setattr(pio.subprocess, "run",
                            lambda cmd, **k: real([sys.executable, "-c", code], **k))
    return install


def test_pio_output_is_decoded_and_stdin_is_not_shared(tmp_path, fake_pio):
    # In an MCP server the child would otherwise read the client's messages.
    p = subprocess.run([sys.executable, "-c",
                        "import subprocess, sys\nfrom muster_cli import pio\n"
                        "real = subprocess.run\npio.find_pio = lambda: 'pio'\n"
                        "code = 'import sys; print(repr(sys.stdin.read()), \"SUCCESS\")'\n"
                        "pio.subprocess.run = lambda cmd, **k: real([sys.executable, '-c', code], **k)\n"
                        "print(pio.build('.')[0]['summary'])"],
                       input="CLIENT MESSAGE", capture_output=True, text=True, cwd=ROOT)
    assert "SUCCESS" in p.stdout and "CLIENT MESSAGE" not in p.stdout, p.stdout + p.stderr
    fake_pio("import sys; sys.stdout.buffer.write(b'\\x81\\x8d\\xff SUCCESS')")
    r = pio.build(tmp_path)[0]
    assert r["ok"] and "SUCCESS" in r["summary"][0]


def test_build_timeout_is_a_clean_error(tmp_path, fake_pio):
    fake_pio("import time; time.sleep(30)")
    with pytest.raises(pio.GenerationError, match="timed out"):
        pio.build(tmp_path, timeout=0.5)


def test_deploy_needs_ports_when_boards_share_an_image(tmp_path, analyse_text, inventory):
    f = inventory("shared_images: true\nboards:\n" + esp("lead", "w1", "w2"))
    with pytest.raises(pio.GenerationError, match="port"):
        pio.deploy(P.load_inventory(f), tmp_path, "lead")


@pytest.mark.parametrize("content", ["{oops", "[]", "{}", '{"lead": "ghost"}'])
def test_deploy_with_a_damaged_plan_file_is_a_clean_error(tmp_path, content):
    (tmp_path / "plan.json").write_text(content)
    with pytest.raises(P.MusterError):
        P.upload(BOARDS, tmp_path)


def test_unwritable_output_is_a_clean_error(tmp_path):
    f = tmp_path / "file"
    f.write_text("")
    with pytest.raises(SystemExit, match="muster: "):
        main(["plan", str(BOARDS), str(SOURCE), "--out", str(f), "--no-wiring"])


# ---------------------------------------------------------------- MCP server
def talk(*lines):
    out = io.BytesIO()
    serve(io.BytesIO(b"\n".join(lines) + b"\n"), out)
    return [json.loads(line) for line in out.getvalue().splitlines()]


PING = b'{"jsonrpc":"2.0","id":99,"method":"ping"}'


@pytest.mark.parametrize("line, code", [
    (b'{"jsonrpc":"2.0","id":1,"method":"initialize","params":[1]}', -32602),
    (b'{"jsonrpc":"2.0","id":1,"method":"tools/call","params":"x"}', -32602),
    (b'{"jsonrpc":"2.0","id":1,"method":"tools/call","params":{"name":"list_boards","arguments":[1]}}',
     -32602),
    (b'{"jsonrpc":"2.0","id":1,"method":7}', -32600),
    (b'{"jsonrpc":"2.0","id":{"a":1},"method":"ping"}', -32600),
    (b'{"jsonrpc":"2.0","id":1}', -32600),
    (b"[]", -32600),
    (b"[" * 100000, -32700),
    (b"\xff\xfe", -32700),
])
def test_bad_messages_get_an_error_and_do_not_stop_the_server(line, code):
    replies = talk(line, PING)
    assert [r.get("error", {}).get("code") for r in replies] == [code, None]
    assert replies[1] == {"jsonrpc": "2.0", "id": 99, "result": {}}


def test_batch_gets_one_array_reply():
    note = b'{"jsonrpc":"2.0","method":"notifications/initialized"}'
    assert talk(b"[" + PING + b"," + note + b"," + PING + b"]") == [
        [{"jsonrpc": "2.0", "id": 99, "result": {}}] * 2]
    assert talk(b"[" + note + b"]") == []


def test_responses_from_the_client_are_ignored():
    assert Server().handle({"jsonrpc": "2.0", "id": 4, "result": {}}) is None


@pytest.mark.parametrize("name, args, expect", [
    ("build_project", {"envs": "nano"}, "envs"),
    ("build_project", {"envs": [1]}, "envs"),
    ("analyze_source", {"source": 5}, "source"),
    ("deploy", {"boards": str(BOARDS), "confirm": "true"}, "confirm"),
    ("generate_project", {"boards": "b", "source": "s", "plan": [1]}, "plan"),
])
def test_tool_argument_types_are_checked(name, args, expect):
    r = call_tool(name, args)
    assert r["isError"] and f"'{expect}' must be" in r["content"][0]["text"]


# ---------------------------------------------------------------- dashboard
@pytest.fixture
def server():
    made = []

    def start(latest):
        h = dashboard.DashServer(("127.0.0.1", 0), dashboard.make_handler(latest))
        threading.Thread(target=h.serve_forever, daemon=True).start()
        made.append(h)
        return h.server_address[1]
    yield start
    for h in made:
        h.shutdown()
        h.server_close()


def test_source_label_with_any_characters(server):
    port = server(dashboard.Latest("replay \u0394\r\nX-Evil: 1.bin"))
    r = urllib.request.urlopen(f"http://127.0.0.1:{port}/")
    assert r.status == 200 and "replay" in r.headers["X-Muster-Source"] and "X-Evil" not in r.headers


def test_loopback_server_rejects_foreign_host_names(server):
    port = server(dashboard.Latest("t"))
    url = f"http://127.0.0.1:{port}/api/frame"
    for host in (f"localhost:{port}", "127.0.0.1", f"[::1]:{port}"):
        assert urllib.request.urlopen(urllib.request.Request(url, headers={"Host": host})).status == 204
    with pytest.raises(urllib.error.HTTPError) as e:        # DNS rebinding
        urllib.request.urlopen(urllib.request.Request(url, headers={"Host": f"evil.example:{port}"}))
    assert e.value.code == 403


def test_second_dashboard_on_the_same_port_is_refused(server):
    port = server(dashboard.Latest("t"))
    with pytest.raises(SystemExit, match="cannot listen"):
        main(["dash", "--demo", "--port", str(port)])


@pytest.mark.parametrize("argv", [["--demo", "--port", "99999"], ["--replay", "no_such_file.bin"]])
def test_dash_bad_arguments_are_clean_errors(argv):
    with pytest.raises(SystemExit, match="muster dash: "):
        main(["dash", *argv])


def test_board_text_is_echoed_without_frame_bytes():
    sim, log = T.DemoCluster(), io.StringIO()
    stream = b"hello\n" + sim.step() + b"M is not a frame, MT neither\n" + sim.step() + b"bye\n"
    chunks = [stream[i:i + 7] for i in range(0, len(stream), 7)]
    latest = dashboard.Latest("t")
    dashboard._pump(lambda: chunks.pop(0) if chunks else None, latest, log, threading.Event())
    assert latest.frames == 2
    assert log.getvalue() == "hello\nM is not a frame, MT neither\nbye\n"


def test_serial_port_that_drops_out_is_reopened(monkeypatch):
    serial = types.ModuleType("serial")         # pyserial is optional: stand in for it
    serial.SerialException = type("SerialException", (OSError,), {})
    monkeypatch.setitem(sys.modules, "serial", serial)
    frame, opened = T.DemoCluster().step(), []

    class Port:
        def __init__(self, *a, **k):
            opened.append(self)
            if len(opened) == 2:
                raise serial.SerialException("still gone")
            self.data = [frame]

        def read(self, n):
            if self.data:
                return self.data.pop()
            if len(opened) == 1:
                raise serial.SerialException("unplugged")
            time.sleep(0.01)
            return b""

        def close(self):
            pass
    serial.Serial = Port
    monkeypatch.setattr(dashboard, "RECONNECT_S", 0.05)
    latest, stop = dashboard.Latest("serial X"), threading.Event()
    dashboard.serial_source("X", 115200, latest, None, stop)
    end = time.time() + 5
    while latest.frames < 2 and time.time() < end:
        time.sleep(0.01)
    stop.set()
    assert latest.frames == 2 and len(opened) == 3 and latest.label == "serial X"


def test_trio_mock_serves_while_another_connection_is_idle():
    mock = ROOT.parents[1] / "firmware" / "examples" / "trio" / "tools" / "trio_mock.py"
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]
    p = subprocess.Popen([sys.executable, str(mock), str(port)], stdout=subprocess.DEVNULL)
    try:
        for _ in range(100):
            try:
                idle = socket.create_connection(("127.0.0.1", port), timeout=1)
                break
            except OSError:
                time.sleep(0.1)
        with idle:                     # browsers open spare connections and send nothing
            s = json.loads(urllib.request.urlopen(f"http://127.0.0.1:{port}/api/state", timeout=5).read())
        assert len(s["boards"]) == 3
    finally:
        p.kill()
        p.wait()


# ---------------------------------------------------------------- the test rig itself
def test_missing_host_compiler_fails_in_ci_and_skips_elsewhere(monkeypatch):
    monkeypatch.delenv("MUSTER_HOST_CXX", raising=False)
    monkeypatch.setattr(shutil, "which", lambda *a, **k: None)
    assert conftest.host_cxx() is None
    monkeypatch.setenv("CI", "true")
    with pytest.raises(pytest.fail.Exception):
        conftest.no_host_cxx()
    monkeypatch.delenv("CI")
    with pytest.raises(pytest.skip.Exception):
        conftest.no_host_cxx()
