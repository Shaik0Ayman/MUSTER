/* SPDX-License-Identifier: GPL-3.0-only */
/* GENERATED from tools/muster-cli/muster_cli/dash/index.html by dash/embed.py.
 * Do not edit: change index.html and re-run embed.py. */
#ifndef MUSTER_DASHBOARD_PAGE_H
#define MUSTER_DASHBOARD_PAGE_H
/* 40712 bytes, kept in flash */
static const char MUSTER_DASHBOARD_PAGE[] = R"MUSTERDASH(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Muster Dashboard</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 34 34'%3E%3Cpath d='M9 11l3-7 5 4 5-4 3 7zM5 13h24v16H5z' fill='%23f5b942'/%3E%3C/svg%3E">
<script>
const sysLight=matchMedia("(prefers-color-scheme:light)");
function pickTheme(){let t;try{t=localStorage.getItem("muster-theme")}catch(e){}document.documentElement.dataset.theme=t||(sysLight.matches?"light":"dark")}
pickTheme();
</script>
<style>
/* --s0..--s7: board colours (0 = lead); this order is colour-blind safe */
:root{color-scheme:dark;--bg:#070b16;--bg2:#0d1428;--card:#111a31;--line:#1f2b4a;--track:#263457;--text:#e6ebf5;--mute:#96a2c0;
--ok:#34d399;--warn:#fbbf24;--bad:#f87171;--a1:#22d3ee;--a2:#a78bfa;
--s0:#cb941a;--s1:#12a5bd;--s2:#ea6a2a;--s3:#a18af0;--s4:#e2559a;--s5:#4d8ef0;--s6:#1fa565;--s7:#d765e0;
--glow:0 0 0 1px #ffffff08,0 10px 30px #0006;--r:16px}
:root[data-theme=light]{color-scheme:light;--bg:#eef2f9;--bg2:#e2e8f4;--card:#fff;--line:#d6deec;--track:#d6deec;--text:#101828;--mute:#55617c;
--ok:#0b7a50;--warn:#9a5b00;--bad:#c22f2f;--a1:#0a86a0;--a2:#7a4fe6;
--s0:#a87008;--s1:#0a86a0;--s2:#d4501a;--s3:#7a4fe6;--s4:#d03c80;--s5:#2a6fdc;--s6:#168a50;--s7:#a83bb8;--glow:0 0 0 1px #0000000a,0 8px 24px #1e293b14}
*{box-sizing:border-box}
html,body{margin:0;background:radial-gradient(1200px 600px at 10% -10%,#22d3ee1a,transparent 60%),radial-gradient(900px 500px at 110% 0%,#a78bfa1f,transparent 60%),var(--bg);color:var(--text);
font:14px/1.45 "Segoe UI",system-ui,-apple-system,Roboto,sans-serif;min-height:100vh}
:focus-visible{outline:2px solid var(--a1);outline-offset:2px}
.wrap{max-width:1400px;margin:0 auto;padding:18px 16px 40px}
header{display:flex;align-items:center;gap:8px 10px;flex-wrap:wrap;margin-bottom:16px}
.logo{display:flex;align-items:center;gap:10px;margin-right:auto}
h1{margin:0;font-weight:800;font-size:22px;letter-spacing:-.3px;line-height:1.3}
.sub{color:var(--mute);font-size:13px}
.pill{display:inline-flex;align-items:center;gap:7px;min-height:32px;padding:4px 12px;border-radius:999px;background:var(--card);border:1px solid var(--line);font-size:13px;color:var(--mute);white-space:nowrap;max-width:100%}
#src{display:block;overflow:hidden;text-overflow:ellipsis}
#state{color:var(--text);font-weight:600}
.dot{width:16px;height:16px;border-radius:50%;background:var(--mute);color:var(--card);display:grid;place-items:center;font:800 11px/1 system-ui,sans-serif}
.live .dot{background:var(--ok);animation:pulse 1.6s infinite}
.stale .dot{background:var(--warn)}.off .dot{background:var(--bad)}
@keyframes pulse{0%{box-shadow:0 0 0 0 #34d39999}70%,100%{box-shadow:0 0 0 7px #34d39900}}
button.pill{cursor:pointer;font-size:16px;color:var(--text)}
button.pill:hover{border-color:var(--mute)}
.grid{display:grid;gap:14px;margin-bottom:14px}
.kpis{grid-template-columns:repeat(auto-fit,minmax(min(145px,100%),1fr))}
.card{position:relative;background:var(--card);border:1px solid var(--line);border-radius:var(--r);box-shadow:var(--glow);padding:14px 16px;min-width:0}
.k .v{font-size:28px;font-weight:750;letter-spacing:-.5px;font-variant-numeric:tabular-nums;line-height:1.15}
.k .v small{font-size:14px;color:var(--mute);font-weight:600;margin-left:3px}
.k .l{color:var(--mute);font-size:12px;text-transform:uppercase;letter-spacing:.6px;margin-top:2px}
.k .t{font-size:12px;margin-top:6px;color:var(--mute);font-variant-numeric:tabular-nums}
.k .t.bad{color:var(--bad);font-weight:600}
.k .bar{height:4px;border-radius:4px;background:var(--track);margin-top:8px;overflow:hidden}
.k .bar i{display:block;height:100%;border-radius:4px;background:linear-gradient(90deg,var(--a1),var(--a2));width:0;transition:width .5s}
.row2{grid-template-columns:minmax(0,1.05fr) minmax(0,1.6fr)}
.row3{grid-template-columns:repeat(3,minmax(0,1fr))}
@media (max-width:1000px){.row2,.row3{grid-template-columns:minmax(0,1fr)}}
h2{margin:0 0 10px;font-size:12px;letter-spacing:.9px;text-transform:uppercase;color:var(--mute);font-weight:700;display:flex;flex-wrap:wrap;align-items:center;gap:2px 8px}
h2 .h{margin-left:auto;text-transform:none;letter-spacing:0;font-weight:500}
canvas{display:block;width:100%}
canvas[tabindex]{touch-action:pan-y;cursor:crosshair;border-radius:6px}
#topo{width:100%;height:330px;display:block}
.legend{display:flex;flex-wrap:wrap;gap:6px 14px;font-size:12px;color:var(--mute);margin-top:8px}
.sw{display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:6px;vertical-align:-1px}
.boards{grid-template-columns:repeat(auto-fill,minmax(min(240px,100%),1fr))}
.bd{border-top:3px solid var(--c)}
.top{display:flex;align-items:start;gap:10px}
h3{margin:0;font-weight:700;font-size:15px}
.meta{color:var(--mute);font-size:12px}
.tag{margin-left:auto;font-size:12px;font-weight:600;padding:2px 8px;border-radius:999px;border:1px solid;white-space:nowrap;color:var(--ok)}
.dead{border-style:dashed;background:var(--bg2)}
.dead .tag{color:var(--bad)}.dead .big{color:var(--mute)}
.top .meta{min-height:35px}
.ring{display:flex;align-items:center;gap:14px;margin:6px 0 8px}
.ring svg{flex:none}
.ring .arc{transition:stroke-dashoffset .5s}
.big{font-size:24px;font-weight:750;font-variant-numeric:tabular-nums}
.big small{font-size:12px;color:var(--mute);font-weight:500}
.kv{display:grid;grid-template-columns:auto 1fr;gap:3px 10px;margin:0;font-size:12.5px;font-variant-numeric:tabular-nums}
.kv dt{color:var(--mute)}
.kv dd{margin:0;text-align:right}
.b{color:var(--bad);font-weight:700}.w{color:var(--warn);font-weight:700}
.cap{color:var(--mute);font-size:12px;margin:10px 0 2px}
.lk+.lk{margin-top:14px}
.lk .t{display:flex;flex-wrap:wrap;justify-content:space-between;gap:0 10px;font-size:13px;margin-bottom:5px}
.meter{height:9px;border-radius:9px;background:var(--track);overflow:hidden}
.meter i{display:block;height:100%;border-radius:9px}
.lk .s{display:flex;gap:2px 12px;flex-wrap:wrap;color:var(--mute);font-size:12px;margin-top:5px;font-variant-numeric:tabular-nums}
#feed{height:250px;overflow:auto;font-size:13px}
#feed ul{list-style:none;margin:0;padding:0}
.ev{display:grid;grid-template-columns:70px 22px 1fr;gap:6px;padding:5px 2px;border-bottom:1px dashed var(--line);align-items:center}
.ev:last-child{border-bottom:0}
.ev time{color:var(--mute);font-variant-numeric:tabular-nums}
.ev .i{width:20px;height:20px;border-radius:6px;border:1px solid;display:grid;place-items:center;font-size:12px;font-weight:800}
label{display:inline-flex;align-items:center;gap:5px;cursor:pointer}
input{accent-color:var(--a1);margin:0;width:15px;height:15px}
.empty{color:var(--mute);font-size:13px;padding:20px 0;text-align:center}
.banner{margin-bottom:14px;padding:10px 14px;border-radius:12px;border:1px solid var(--warn);background:#fbbf2414;font-size:13.5px}
.banner b{color:var(--warn)}
.banner.off{border-color:var(--bad);background:#f8717114}.banner.off b{color:var(--bad)}
[hidden]{display:none!important}
.old{filter:saturate(.25)}
footer{color:var(--mute);font-size:12px;margin-top:18px;text-align:center}
footer a{color:inherit}
.tip{font:inherit;letter-spacing:inherit;text-transform:inherit;color:inherit;background:none;border:0;border-bottom:1px dotted;padding:0;cursor:help}
.tip:hover::after,.tip:focus::after{content:attr(data-tip);position:absolute;z-index:5;left:10px;right:10px;top:calc(100% - 8px);text-transform:none;letter-spacing:0;font-size:12.5px;font-weight:400;text-align:left}
h2 .tip::after{top:36px!important}
#tt,.tip::after{padding:8px 10px;border-radius:10px;background:var(--bg2);color:var(--text);border:1px solid var(--mute);box-shadow:0 8px 24px #0005}
#tt{position:fixed;z-index:9;pointer-events:none;font-size:12.5px;font-variant-numeric:tabular-nums;white-space:nowrap}
#tt div{display:flex;align-items:center}#tt b{margin-left:auto;padding-left:14px}
@media (prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<div class="wrap">
<header>
  <div class="logo">
    <svg width="34" height="34" viewBox="0 0 34 34" aria-hidden="true"><path d="M9 11l3-7 5 4 5-4 3 7z" fill="#ffd166"/><rect x="5" y="12" width="24" height="17" rx="5" fill="#f5b942"/><rect x="13" y="16" width="8" height="8" rx="2" fill="#0b1020"/></svg>
    <div><h1>Muster</h1><div class="sub" id="subtitle">cluster dashboard</div></div>
  </div>
  <span class="pill" id="src">source: …</span>
  <span class="pill" id="uptime">lead up –</span>
  <span class="pill" id="state" role="status"><span class="dot" id="dot" aria-hidden="true">…</span><span id="stateText">connecting</span></span>
  <button class="pill" id="theme" title="Switch light/dark" aria-label="Switch light/dark theme">◐</button>
</header>

<div class="banner" id="banner" hidden></div>

<main id="main">
<section class="grid kpis" aria-label="Key numbers">
  <div class="card k"><div class="v" id="kAlive">–</div><div class="l">boards alive</div><div class="t" id="kAliveT">&nbsp;</div></div>
  <div class="card k"><div class="v" id="kRate">–</div><div class="l">calls / second</div><div class="t" id="kRateT">&nbsp;</div></div>
  <div class="card k"><div class="v" id="kDelay">–</div><div class="l"><button class="tip" data-tip="End to end, as the caller sees it: from muster_call to the result, including retries and failover. Average of about the last 8 calls.">delay (avg)</button></div><div class="t" id="kDelayT">&nbsp;</div></div>
  <div class="card k"><div class="v" id="kP95">–</div><div class="l"><button class="tip" data-tip="Per attempt: from the lead dispatching a call to a board until that board's result arrives. p50: half took no longer; p95: 95% took no longer. Estimated from the last ~10 s.">latency p50 / p95</button></div><div class="t" id="kP95T">&nbsp;</div></div>
  <div class="card k"><div class="v" id="kOk">–</div><div class="l">success rate</div><div class="t" id="kOkT">&nbsp;</div><div class="bar"><i id="kOkBar"></i></div></div>
  <div class="card k"><div class="v" id="kUtil">–</div><div class="l"><button class="tip" data-tip="Average across live workers of the share of time each had a call in flight, as seen by the lead.">cluster load</button></div><div class="t" id="kUtilT">&nbsp;</div><div class="bar"><i id="kUtilBar"></i></div></div>
</section>

<div class="grid row2">
  <section class="card"><h2>Topology <span class="h">line width = calls/s · ring = load</span></h2><svg id="topo" role="img" aria-label="Cluster topology"></svg></section>
  <section class="card"><h2>Delay &amp; latency <span class="h">averages, last 2 min</span></h2><canvas id="cLat" height="290" tabindex="0" role="img"></canvas><div class="legend" id="latLegend"></div></section>
</div>

<div class="grid row3">
  <section class="card"><h2>Throughput <span class="h">calls/s, last 2 min</span></h2><canvas id="cRate" height="200" tabindex="0" role="img"></canvas></section>
  <section class="card"><h2>Latency spread <span class="h">attempts, last ~10 s</span></h2><canvas id="cHist" height="200" role="img"></canvas></section>
  <section class="card"><h2>Who did the work <span class="h">share of calls</span></h2><canvas id="cShare" height="170" role="img" aria-label="Share of calls per board, listed below"></canvas><div class="legend" id="shareLegend"></div></section>
</div>

<h2 style="margin:4px 2px 10px">Boards</h2>
<div class="grid boards" id="boards"><div class="card empty">Waiting for the first snapshot…</div></div>

<div class="grid row2">
  <section class="card"><h2>Links <span class="h"><button class="tip" data-tip="Muster payload bytes (both directions) against the link's nominal rate. Ignores CAN bit stuffing and radio overhead, so the true wire load is higher.">payload load</button></span></h2><div id="links"><div class="empty">No links yet</div></div></section>
  <section class="card"><h2>Cluster events <span class="h"><span id="evH"></span> <label><input type="checkbox" id="calls" checked>show every call</label></span></h2><div id="feed" tabindex="0" role="region" aria-label="Cluster events, newest first, by lead uptime"><div class="empty">Nothing yet</div></div></section>
</div>
</main>

<footer>Muster telemetry v1 · counters from the lead (<code>MUSTER_TELEMETRY</code>) · rates computed in your browser ·
<a href="https://github.com/Shaik0Ayman/MUSTER/blob/main/docs/TELEMETRY.md">what these numbers mean</a></footer>
</div>
<div id="tt" hidden></div>

<script>
"use strict";
const POLL_MS = 500, TIMEOUT_MS = 4000, HISTORY_MS = 120000, RATE_WIN_MS = 2000, HIST_WIN_MS = 10000, GAP_MS = 5000;
const EDGES = [500,1000,2000,5000,10000,20000,50000];
const BUCKETS = ["0–.5",".5–1","1–2","2–5","5–10","10–20","20–50","50+"];
const FONT = "px Segoe UI, system-ui, sans-serif";
const $ = id => document.getElementById(id);
const still = matchMedia("(prefers-reduced-motion:reduce)");
let C = {}; /* theme colours, re-read on every draw */
function theme(){ const s = getComputedStyle(document.documentElement); for (const k of "line text mute a1 s0 s1 s2 s3 s4 s5 s6 s7".split(" ")) C[k] = s.getPropertyValue("--" + k).trim(); C.s8 = C.mute; }
/* skip unchanged HTML: keeps text selection and scrolling */
function put(el, html){ if (el._h !== html){ el._h = html; el.innerHTML = html; } }

/* ---------- decode one frame (docs/TELEMETRY.md) ---------- */
function crc16(b, s, e){let c=0xFFFF;for(let i=s;i<e;i++){c^=b[i]<<8;for(let k=0;k<8;k++)c=(c&0x8000)?((c<<1)^0x1021)&0xFFFF:(c<<1)&0xFFFF;}return c;}
function decode(buf){
  const b = new Uint8Array(buf), n = b.length;
  if (n < 7 || b[0] !== 77 || b[1] !== 84) throw new Error("not a telemetry frame");
  if (b[2] !== 1) throw new Error("telemetry version " + b[2] + ", this page reads version 1");
  const plen = b[3] | b[4] << 8;
  if (plen + 7 !== n) throw new Error("length mismatch");
  if (crc16(b, 2, n - 2) !== (b[n-2] | b[n-1] << 8)) throw new Error("bad CRC");
  const v = new DataView(b.buffer, b.byteOffset + 5, plen); let o = 0;
  const u8=()=>v.getUint8(o++), u16=()=>{const x=v.getUint16(o,true);o+=2;return x}, u32=()=>{const x=v.getUint32(o,true);o+=4;return x};
  const s = {seq:u16(), t_ms:u32(), lead:u8()}; const nl=u8(), nn=u8(); s.has_us=!!(u8()&1);
  s.ok=u32(); s.failed=u32(); s.retries=u32(); s.delay_last=u32(); s.delay_avg=u32(); s.delay_max=u32();
  s.hist=[]; for(let i=0;i<8;i++) s.hist.push(u16());
  s.links=[]; for(let i=0;i<nl;i++) s.links.push({kbps:u16(),mtu:u16(),tx_frames:u32(),tx_bytes:u32(),rx_frames:u32(),rx_bytes:u32(),tx_fail:u32()});
  s.nodes=[]; for(let i=0;i<nn;i++){const d={id:u8(),alive:!!u8(),cores:u8(),flags:u8(),inflight:u8(),clock_mhz:u16(),ram_kb:u16(),uid:u32(),queued:u32(),ok:u32(),failed:u32(),retries:u32(),busy_us:u32(),lat_last:u32(),lat_avg:u32(),lat_min:u32(),lat_max:u32()};d.lead=d.id===s.lead;s.nodes.push(d);}
  const ne=u8(); s.events=[]; for(let i=0;i<ne;i++) s.events.push({seq:u16(),t_ms:u32(),ev:u8(),a:u8(),b:u8()});
  return s;
}

/* ---------- state ---------- */
let hist = [], last = null, D = null, lastNew = 0, source = "", events = [], lastEvSeq = null, missed = 0, fails = 0;
let series = []; /* {t, rate, delay, lat:{id: avg}}, one per snapshot */
let slots = {}; /* board id -> colour slot; 8 = all colours taken */
const col = id => slots[id] < 8 ? `var(--s${slots[id]})` : "var(--mute)", hex = id => C["s" + slots[id]];
const d32 = (a, b) => (a - b) >>> 0, d16 = (a, b) => (a - b) & 0xFFFF, back = (a, b) => d32(a, b) > 0x7FFFFFFF;
const fmtUs = us => us >= 1e6 ? (us/1e6).toFixed(2)+" s" : us >= 9950 ? (us/1e3).toFixed(0)+" ms" : us >= 1e3 ? (us/1e3).toFixed(1)+" ms" : Math.round(us)+" µs";
const fmtN = x => x >= 1e6 ? (x/1e6).toFixed(1)+"M" : x >= 1e4 ? (x/1e3).toFixed(1)+"k" : String(Math.round(x));
const fmtT = ms => {const s=Math.floor(ms/1000),d=Math.floor(s/86400),h=Math.floor(s/3600)%24,m=Math.floor(s/60)%60;return (d?d+"d ":"")+(d||h?h+"h ":"")+m+"m "+String(s%60).padStart(2,"0")+"s";};
const fmtR = v => v == null ? "–" : v.toFixed(v < 100 ? 1 : 0);
const nameOf = n => n.lead ? "Lead" : "Node " + n.id + (n.clock_mhz && n.clock_mhz <= 20 ? " · AVR" : "");

function older(ms){ for (let i = hist.length - 1; i >= 0; i--) if (last.t - hist[i].t >= ms) return hist[i]; return hist[0]; }

/* ---------- derive everything from two snapshots ---------- */
function derive(){
  const p = older(RATE_WIN_MS), two = p !== last, dt = Math.max(1, last.t - p.t) / 1000;
  const ph = older(HIST_WIN_MS);
  const D = {rate: two ? d32(last.ok + last.failed, p.ok + p.failed) / dt : null, nodes: [], links: []};
  let utilSum = 0, utilCnt = 0, totalCalls = 0;
  for (const n of last.nodes){
    let q = p.nodes.find(x => x.id === n.id && x.uid === n.uid) || n;
    if (back(n.ok, q.ok) || back(n.failed, q.failed)) q = n; /* counters were reset */
    const util = Math.min(100, d32(n.busy_us, q.busy_us) / (dt * 1e4));
    totalCalls += n.ok + n.failed;
    if (n.alive && !n.lead){ utilSum += util; utilCnt++; }
    D.nodes.push({...n, rate: d32(n.ok + n.failed, q.ok + q.failed) / dt, util});
  }
  for (const x of D.nodes) x.share = totalCalls ? (x.ok + x.failed) / totalCalls * 100 : 0;
  D.util = utilCnt && two ? utilSum / utilCnt : null;
  last.links.forEach((l, i) => {
    const q = p.links[i] || l, bytes = d32(l.tx_bytes, q.tx_bytes) + d32(l.rx_bytes, q.rx_bytes);
    D.links.push({...l, i, fps: (d32(l.tx_frames, q.tx_frames) + d32(l.rx_frames, q.rx_frames)) / dt,
      bps: bytes / dt, load: l.kbps ? Math.min(100, bytes * 8 / (l.kbps * 1000 * dt) * 100) : null});
  });
  const hd = last.hist.map((h, i) => d16(h, ph.hist[i])), tot = hd.reduce((a, b) => a + b, 0);
  const pct = q => { let acc = 0; for (let i = 0; i < 7; i++){ acc += hd[i]; if (acc >= q * tot) return "≤ " + fmtUs(EDGES[i]); } return "> " + fmtUs(EDGES[6]); };
  D.hist = hd; D.histTot = tot; if (tot){ D.p50 = pct(.5); D.p95 = pct(.95); }
  return D;
}

/* ---------- drawing helpers ---------- */
function setupCanvas(c){ /* null while hidden: no width */
  const r = window.devicePixelRatio || 1, w = c.clientWidth, h = c._hh || (c._hh = +c.getAttribute("height")); if (w < 60) return null;
  const W = Math.round(w * r), H = Math.round(h * r);
  if (c.width !== W || c.height !== H){ c.width = W; c.height = H; c.style.height = h + "px"; }
  const g = c.getContext("2d"); g.setTransform(r, 0, 0, r, 0, 0); g.clearRect(0, 0, w, h); g.lineJoin = "round"; return [g, w, h];
}
/* missing values and long silences leave a gap */
function trace(g, pts, X, Y, base, color, width, fill){
  const runs = []; let run = null, pt = 0;
  for (const [t, v] of pts){ if (v == null){ run = null; continue; } if (!run || t - pt > GAP_MS) runs.push(run = []); run.push([X(t), Y(v)]); pt = t; }
  for (const r of runs){
    const e = r[r.length-1]; if (r.length < 2) r.push([e[0] + 1, e[1]]);
    const line = () => { g.beginPath(); r.forEach((p, i) => i ? g.lineTo(p[0], p[1]) : g.moveTo(p[0], p[1])); };
    if (fill){ line(); g.lineTo(r[r.length-1][0], base); g.lineTo(r[0][0], base); g.closePath(); g.globalAlpha = .13; g.fillStyle = color; g.fill(); g.globalAlpha = 1; }
    line(); g.strokeStyle = color; g.lineWidth = width; g.stroke();
  }
}
const charts = {}; let hover = null; /* {id, t, y} */
function lineChart(id, lines, fmt, what){
  const c = $(id), cv = setupCanvas(c); if (!cv) return;
  const [g, w, h] = cv, L = 50, R = 10, T = 10, B = 22, tmax = last.t, tmin = tmax - HISTORY_MS;
  const rows = series.filter(s => s.t >= tmin), vals = rows.flatMap(s => lines.map(l => l.get(s))).filter(v => v != null);
  const top = Math.max(1, ...vals) * 1.05, e = 10 ** Math.floor(Math.log10(top / 4)), m = top / 4 / e, step = (m <= 1 ? 1 : m <= 2 ? 2 : m <= 5 ? 5 : 10) * e, ymax = Math.ceil(top / step) * step;
  const X = t => L + (w-L-R) * (t - tmin) / HISTORY_MS, Y = v => T + (h-T-B) * (1 - v / ymax);
  g.font = 11 + FONT; g.fillStyle = C.mute; g.strokeStyle = C.line; g.lineWidth = 1;
  for (let v = 0; v <= ymax * 1.001; v += step){ const y = Math.round(Y(v)) + .5; g.beginPath(); g.moveTo(L, y); g.lineTo(w-R, y); g.stroke(); g.textAlign = "right"; g.fillText(v ? fmt(v).replace(/\.0(?!\d)/, "") : "0", L - 7, y + 3.5); }
  for (let s = 0; s <= 120; s += 30){ g.textAlign = s === 0 ? "right" : s === 120 ? "left" : "center"; g.fillText(s ? "−" + s + " s" : "now", X(tmax - s * 1000), h - 5); }
  if (!vals.length){ g.textAlign = "center"; g.font = 13 + FONT; g.fillText("no calls yet", (L + w) / 2, h / 2 - 8); }
  for (const l of lines) trace(g, rows.map(s => [s.t, l.get(s)]), X, Y, h - B, l.color, l.width, l.fill);
  charts[id] = {rows, tAt: x => tmin + (x - L) / (w-L-R) * HISTORY_MS, redraw: () => lineChart(id, lines, fmt, what)};
  const now = lines.map(l => [l.name, rows.length ? l.get(rows[rows.length-1]) : null]).filter(x => x[1] != null).map(x => x[0] + " " + fmt(x[1]));
  c.setAttribute("aria-label", `${what}, last 2 minutes. Now: ${now.join(", ") || "no data"}. Arrow keys read earlier values.`);
  if (!hover || hover.id !== id) return;
  const row = rows.reduce((a, s) => !a || Math.abs(s.t - hover.t) < Math.abs(a.t - hover.t) ? s : a, null); if (!row) return;
  const x = X(row.t); g.strokeStyle = C.mute; g.lineWidth = 1; g.beginPath(); g.moveTo(x, T); g.lineTo(x, h-B); g.stroke();
  let html = `<div>${((tmax - row.t) / 1000).toFixed(0)} s ago</div>`;
  for (const l of lines){ const v = l.get(row); if (v == null) continue; g.fillStyle = l.color; g.beginPath(); g.arc(x, Y(v), 4, 0, 7); g.fill();
    html += `<div><span class="sw" style="background:${l.color}"></span>${l.name}<b>${fmt(v)}</b></div>`; }
  const r = c.getBoundingClientRect(); tip(html, r.left + x, hover.y == null ? r.top + 20 : hover.y);
}
function tip(html, x, y){ const t = $("tt"); t.hidden = false; put(t, html); const w = t.offsetWidth, h = t.offsetHeight;
  t.style.left = Math.max(6, x + 14 + w > innerWidth ? x - 14 - w : x + 14) + "px"; t.style.top = Math.max(6, Math.min(y, innerHeight - h - 6)) + "px"; }
function untip(){ const h = hover; hover = null; $("tt").hidden = true; if (h && charts[h.id]) charts[h.id].redraw(); }
function histChart(){
  const c = $("cHist"), cv = setupCanvas(c); if (!cv) return;
  const [g, w, h] = cv, B = 34, T = 18, max = Math.max(1, ...D.hist), bw = w / 8, thin = Math.min(bw - 4, 40);
  g.textAlign = "center"; g.strokeStyle = C.line; g.beginPath(); g.moveTo(0, h-B+.5); g.lineTo(w, h-B+.5); g.stroke();
  D.hist.forEach((v, i) => {
    const bh = v && Math.max(3, (h-B-T) * v / max), x = (i + .5) * bw, y = h - B - bh, r = Math.min(4, bh), x0 = x - thin/2;
    if (v){ g.fillStyle = C.a1; g.beginPath(); g.moveTo(x0, h-B); g.arcTo(x0, y, x, y, r); g.arcTo(x0+thin, y, x0+thin, h-B, r); g.lineTo(x0+thin, h-B); g.fill();
      g.fillStyle = C.text; g.font = 11 + FONT; g.fillText(fmtN(v), x, y - 5); }
    g.fillStyle = C.mute; g.font = (w < 300 ? 10 : 11) + FONT; g.fillText(BUCKETS[i], x, h - 19);
  });
  g.font = 11 + FONT; g.fillText("latency, milliseconds", w / 2, h - 4);
  if (!D.histTot){ g.font = 13 + FONT; g.fillText("no recent attempts", w / 2, h / 2 - 8); }
  c.setAttribute("aria-label", "Attempts by latency in milliseconds. " + D.hist.map((v, i) => BUCKETS[i] + ": " + v).join(", "));
}
function donut(){
  const cv = setupCanvas($("cShare")); if (!cv) return;
  const [g, w, h] = cv, cx = w / 2, cy = h / 2, r = Math.min(w, h) / 2 - 15; g.lineWidth = 20;
  let a = -Math.PI / 2; const calls = D.nodes.filter(n => n.share);
  if (!calls.length){ g.strokeStyle = C.line; g.beginPath(); g.arc(cx, cy, r, 0, 7); g.stroke(); }
  for (const n of calls){ const da = n.share / 50 * Math.PI, gap = calls.length > 1 ? Math.min(.015, da / 4) : 0; /* a sliver must not become a full ring */
    g.strokeStyle = hex(n.id); g.beginPath(); g.arc(cx, cy, r, a + gap, a + da - gap); g.stroke(); a += da; }
  g.fillStyle = C.text; g.font = "700 22" + FONT; g.textAlign = "center";
  g.fillText(fmtN(last.ok + last.failed), cx, cy + 4); g.font = 11 + FONT; g.fillStyle = C.mute; g.fillText("calls total", cx, cy + 20);
}
function spark(c, id){
  const cv = setupCanvas(c); if (!cv || !series.length) return;
  const [g, w, h] = cv, pts = series.map(s => [s.t, s.lat[id]]), mx = Math.max(1, ...pts.map(p => p[1] || 0)) * 1.15, t0 = pts[0][0], span = Math.max(1, last.t - t0);
  trace(g, pts, t => (w - 2) * (t - t0) / span + 1, v => h - 1 - (h - 3) * v / mx, h, hex(id), 1.6, true);
}

/* ---------- panels ---------- */
function topo(){
  const svg = $("topo"), W = svg.clientWidth && svg.clientWidth < 430 ? 330 : 520, H = 330, cx = W / 2, cy = H / 2 + 6;
  const lead = D.nodes.find(n => n.lead), others = D.nodes.filter(n => !n.lead), N = others.length;
  const maxRate = Math.max(1, ...others.map(n => n.rate)), r = N > 8 ? Math.max(12, 250 / N) : 30;
  let s = `<defs><radialGradient id="lg"><stop offset="0" stop-color="#f5b942" stop-opacity=".35"/><stop offset="1" stop-color="#f5b942" stop-opacity="0"/></radialGradient></defs>
  <circle cx="${cx}" cy="${cy}" r="90" fill="url(#lg)"/>`;
  const pos = others.map((n, i) => { const a = -Math.PI / 2 + i * 2 * Math.PI / N; return [n, Math.round(cx + Math.cos(a) * (cx - 42)), Math.round(cy + Math.sin(a) * 118), n.alive ? col(n.id) : "var(--bad)"]; });
  for (const [n, x, y, c] of pos){
    s += `<line x1="${cx}" y1="${cy}" x2="${x}" y2="${y}" stroke="${c}" stroke-opacity=".55" stroke-width="${n.alive ? 1.5 + 7 * n.rate / maxRate : 2}" ${n.alive ? "" : 'stroke-dasharray="4 7"'} stroke-linecap="round"/>`;
    /* few distinct speeds, so a dot keeps its place across redraws */
    if (n.alive && n.rate > 0 && !still.matches) s += `<circle r="5" fill="${c}" stroke="var(--card)" stroke-width="2"><animateMotion dur="${[2.2, 1.6, 1.1, .7][Math.min(3, Math.floor(4 * n.rate / maxRate))]}s" repeatCount="indefinite" path="M${cx},${cy} L${x},${y} L${cx},${cy}"/></circle>`;
  }
  for (const [n, x, y, c] of pos){
    const circ = 2 * Math.PI * (r + 6);
    s += `<circle cx="${x}" cy="${y}" r="${r + 9}" fill="var(--card)"/><circle cx="${x}" cy="${y}" r="${r + 6}" fill="none" stroke="var(--track)" stroke-width="5"/>
    ${n.alive && n.util >= .5 ? `<circle cx="${x}" cy="${y}" r="${r + 6}" fill="none" stroke="${c}" stroke-width="5" stroke-linecap="round" stroke-dasharray="${circ}" stroke-dashoffset="${circ * (1 - n.util / 100)}" transform="rotate(-90 ${x} ${y})"/>` : ""}
    <circle cx="${x}" cy="${y}" r="${r}" fill="${c}" fill-opacity=".14" stroke="${c}" ${n.alive ? "" : 'stroke-dasharray="4 4"'}/>
    <text x="${x}" y="${y - 1}" text-anchor="middle" font-size="15" font-weight="700" fill="var(--text)">${n.id}</text>
    <text x="${x}" y="${y + 13}" text-anchor="middle" font-size="11" fill="var(--${n.alive ? "mute" : "bad"})">${n.alive ? Math.round(n.util) + "%" : "✕ lost"}</text>`;
  }
  if (lead) s += `<path d="M${cx-16} ${cy-30} l6 -14 l10 8 l10 -8 l6 14 z" fill="#ffd166" stroke="#7a5200" stroke-width="1.5"/>
    <rect x="${cx-44}" y="${cy-28}" width="88" height="56" rx="14" fill="#96600f" stroke="#ffd166" stroke-opacity=".6"/>
    <text x="${cx}" y="${cy-2}" text-anchor="middle" font-size="15" font-weight="800" fill="#fff7e6">LEAD</text>
    <text x="${cx}" y="${cy+15}" text-anchor="middle" font-size="12" fill="#fff7e6">${fmtR(D.rate)} calls/s</text>`;
  if (!N) s += `<text x="${cx}" y="${H - 30}" text-anchor="middle" font-size="13" fill="var(--mute)">no workers have joined yet</text>`;
  svg.setAttribute("viewBox", `0 0 ${W} ${H}`); put(svg, s);
  svg.setAttribute("aria-label", "Lead connected to " + (others.map(n => `node ${n.id} (${n.alive ? Math.round(n.util) + "% load" : "lost"})`).join(", ") || "no workers"));
}

const cards = {}, RC = 2 * Math.PI * 32;
function boards(){
  const box = $("boards");
  if (box.querySelector(".empty")) box.textContent = "";
  for (const id in cards) if (!D.nodes.some(n => n.id == id)){ cards[id].remove(); delete cards[id]; }
  D.nodes.forEach((n, i) => {
    let el = cards[n.id];
    if (!el){
      el = cards[n.id] = document.createElement("section");
      el.innerHTML = `<div class="top"><div><h3></h3><div class="meta"></div></div><span class="tag"></span></div>
      <div class="ring"><svg width="76" height="76" viewBox="0 0 76 76" role="img"><circle cx="38" cy="38" r="32" fill="none" stroke="var(--track)" stroke-width="8"/>
      <circle class="arc" cx="38" cy="38" r="32" fill="none" stroke="var(--c)" stroke-width="8" stroke-dasharray="${RC}" stroke-dashoffset="${RC}" transform="rotate(-90 38 38)"/>
      <text x="38" y="38" text-anchor="middle" font-size="14" font-weight="700" fill="var(--text)"></text><text x="38" y="50" text-anchor="middle" font-size="11" fill="var(--mute)">load</text></svg><div></div></div>
      <dl class="kv"></dl><dl class="kv" style="margin-top:3px"></dl><div class="cap">Average latency, last 2 min</div><canvas height="34" aria-hidden="true"></canvas>`;
    }
    if (box.children[i] !== el) box.insertBefore(el, box.children[i] || null);
    const q = s => el.querySelector(s), u = n.alive ? n.util : 0, any = n.ok + n.failed, kv = el.querySelectorAll("dl");
    const spec = [n.clock_mhz && n.clock_mhz + " MHz", n.cores && n.cores + (n.cores > 1 ? " cores" : " core"), n.ram_kb && (n.ram_kb >= 1024 ? (n.ram_kb/1024).toFixed(1) + " MB" : n.ram_kb + " KB"), n.flags & 1 && "FPU", n.flags & 2 && "WiFi", n.flags & 4 && "BLE"];
    el.className = "card bd" + (n.alive ? "" : " dead"); el.style.setProperty("--c", col(n.id));
    put(q("h3"), nameOf(n)); put(q(".meta"), spec.filter(Boolean).join(" · "));
    put(q(".tag"), n.alive ? "✓ alive" : "✕ lost");
    q(".arc").style.strokeDashoffset = RC * (1 - u / 100); q("text").textContent = Math.round(u) + "%"; q("svg").setAttribute("aria-label", Math.round(u) + "% load");
    put(q(".ring>div"), `<div class="big">${fmtR(n.rate)}<small> calls/s</small></div><div class="meta">${n.share.toFixed(0)}% of calls<br>${n.inflight} in flight</div>`);
    put(kv[0], `<dt>Latency last / avg</dt><dd>${any ? fmtUs(n.lat_last)+" / "+fmtUs(n.lat_avg) : "–"}</dd>
      <dt>Latency min / max</dt><dd>${any ? fmtUs(n.lat_min)+" / "+fmtUs(n.lat_max) : "–"}</dd>
      <dt>Completed / failed</dt><dd>${fmtN(n.ok)} / <span class="${n.failed ? "b" : ""}">${fmtN(n.failed)}</span></dd>
      <dt>Retries (went quiet)</dt><dd class="${n.retries ? "w" : ""}">${n.retries}</dd>
      <dt>Queued work</dt><dd>${n.queued} units</dd>`);
    put(kv[1], `<dt>Chip ID</dt><dd style="font-family:ui-monospace,Consolas,monospace">${n.uid.toString(16).toUpperCase().padStart(8,"0")}</dd>`);
    spark(q("canvas"), n.id);
  });
}

function links(){
  const kinds = l => l.mtu <= 8 ? "CAN" : l.kbps >= 1000 && l.mtu <= 64 ? "radio / SPI" : "serial / SPI";
  put($("links"), D.links.map(l => {
    const hot = l.load > 70, c = hot ? "var(--bad)" : "linear-gradient(90deg,var(--a1),var(--a2))";
    return `<div class="lk"><div class="t"><b>Link ${l.i} · ${kinds(l)}</b><span>${hot ? '<span class="b">⚠ busy</span> · ' : ""}${l.load == null ? "nominal rate not set" : l.load.toFixed(1) + "% of " + (l.kbps >= 1000 ? (l.kbps/1000)+" Mbit/s" : l.kbps+" kbit/s")}</span></div>
    <div class="meter"><i style="width:${l.load ? Math.max(l.load, .6) : 0}%;background:${c}"></i></div>
    <div class="s"><span>${l.fps.toFixed(0)} frames/s</span><span>${fmtN(l.bps)} B/s</span><span>MTU ${l.mtu} B</span>
    <span>${fmtN(l.tx_frames)} tx · ${fmtN(l.rx_frames)} rx total</span><span class="${l.tx_fail ? "w" : ""}">${fmtN(l.tx_fail)} send failures</span></div></div>`;
  }).join("") || '<div class="empty">No links yet</div>');
}

const EV = {0:["warn","↺",()=>"lead restarted: its counters start again"],
  1:["ok","+",e=>`node <b>${e.a}</b> joined`], 2:["bad","×",e=>`node <b>${e.a}</b> lost: calls move to the others`],
  3:["a2","→",e=>`task ${e.a} placed on node <b>${e.b}</b>`], 4:["a1","=",e=>`task ${e.a} done on node <b>${e.b}</b>`],
  5:["warn","↻",e=>`task ${e.a}: node <b>${e.b}</b> didn't answer, retrying`], 6:["ok","+",e=>`accepted by lead ${e.a}`],
  7:["bad","v",e=>`node ${e.a} speaks protocol v${e.b}`], 8:["bad","!",e=>`refused node ${e.a} (code ${e.b})`],
  9:["a2","»",e=>`module ${e.a} → node <b>${e.b}</b>`], 10:["a2","−",e=>`module ${e.a} taken from node <b>${e.b}</b>`],
  11:["warn","#",e=>`ID clash: node ${e.a} is now ${e.b}`]};
const routine = e => e.ev === 3 || e.ev === 4;   /* every call makes these */
function feed(){
  const all = $("calls").checked, list = events.filter(e => all || !routine(e)).slice(-60).reverse();
  put($("feed"), list.length ? "<ul>" + list.map(e => { const [c, s, f] = EV[e.ev] || ["mute", "•", () => `event ${e.ev}: ${e.a} ${e.b}`];
    return `<li class="ev"><time>${fmtT(e.t_ms).replace(/^0m 0?/,"")}</time><span class="i" style="color:var(--${c})" aria-hidden="true">${s}</span><span>${f(e)}</span></li>`; }).join("") + "</ul>"
    : `<div class="empty">${events.length ? "Only calls so far" : "Nothing yet"}</div>`);
  $("evH").textContent = missed ? fmtN(missed) + " missed between snapshots ·" : "";
}

/* ---------- main loop ---------- */
function ingest(s){
  if (last && s.seq === last.seq && s.t_ms === last.t_ms) return false;
  const restart = last && (back(s.t_ms, last.t_ms) || back(s.ok, last.ok) || back(s.failed, last.failed));
  if (restart){ hist = []; series = []; lastEvSeq = null; missed = 0; events = [{ev:0, t_ms:0}]; }
  s.t = last && !restart ? last.t + d32(s.t_ms, last.t_ms) : s.t_ms;      /* survives the millis() wrap */
  if (last && s.t - last.t > HISTORY_MS) hist = [];   /* the PC slept: too old to compare */
  last = s; hist.push(s); while (hist.length > 2 && s.t - hist[0].t > HIST_WIN_MS + 5000) hist.shift();
  for (const id in slots) if (!s.nodes.some(n => n.id == id)) delete slots[id];
  for (const n of s.nodes){
    if (n.lead) slots[n.id] = 0;
    else if (!slots[n.id]){ const used = s.nodes.map(m => slots[m.id]); let k = 1; while (k < 8 && used.includes(k)) k++; slots[n.id] = k; }
  }
  for (const e of s.events){
    const ahead = lastEvSeq === null ? 1 : d16(e.seq, lastEvSeq);
    if (!ahead || ahead > 0x7FFF) continue; /* already seen */
    missed += ahead - 1; lastEvSeq = e.seq; events.push(e);
  }
  while (events.length > 200){ const i = events.findIndex(routine); events.splice(Math.max(i, 0), 1); }   /* drop per-call noise first */
  return true;
}
function record(){
  const row = {t: last.t, rate: D.rate, delay: last.ok + last.failed ? last.delay_avg : null, lat: {}};
  for (const n of D.nodes) row.lat[n.id] = n.ok + n.failed && n.alive ? n.lat_avg : null;
  series.push(row); while (series[0].t < last.t - HISTORY_MS - 2000) series.shift();
}

function draw(){
  if (!D || document.hidden) return;
  theme();
  const alive = D.nodes.filter(n => n.alive).length, lost = D.nodes.length - alive, total = last.ok + last.failed;
  put($("kAlive"), `${alive}<small>/ ${D.nodes.length}</small>`);
  $("kAliveT").textContent = lost ? `✕ ${lost} lost` : D.nodes.length > 1 ? "everyone's here" : "no workers yet"; $("kAliveT").className = lost ? "t bad" : "t";
  $("kRate").textContent = fmtR(D.rate);
  $("kRateT").textContent = `${fmtN(total)} calls since the lead started`;
  $("kDelay").textContent = total ? fmtUs(last.delay_avg) : "–";
  $("kDelayT").textContent = total ? `last ${fmtUs(last.delay_last)} · worst ${fmtUs(last.delay_max)}` : "no calls yet";
  $("kP95").textContent = D.p50 || "–";
  $("kP95T").textContent = D.p95 ? `p95 ${D.p95} · ${fmtN(D.histTot)} attempts` : "no recent attempts";
  const okp = total ? last.ok / total * 100 : 0;
  put($("kOk"), total ? `${!last.failed ? "100" : okp > 99.99 ? "&gt;99.99" : okp.toFixed(okp > 99 ? 2 : 1)}<small>%</small>` : "–");
  $("kOkT").textContent = `${fmtN(last.failed)} failed · ${fmtN(last.retries)} retries`;
  $("kOkBar").style.width = okp + "%";
  put($("kUtil"), D.util == null ? "–" : `${D.util.toFixed(0)}<small>%</small>`);
  $("kUtilT").textContent = D.nodes.some(n => n.alive && !n.lead) ? "average over live workers" : "no live workers";
  $("kUtilBar").style.width = (D.util || 0) + "%";
  $("uptime").textContent = "lead up " + fmtT(last.t_ms);
  $("subtitle").textContent = `lead = node ${last.lead} · snapshot #${last.seq}${last.has_us ? "" : " · ms clock"}`;

  const lines = [{name:"delay (end to end)", color:C.s0, get:s => s.delay, width:2.6, fill:true}];
  for (const n of D.nodes) if (!n.lead) lines.push({name:`node ${n.id} latency`, color:hex(n.id), get:s => s.lat[n.id], width:1.8});
  lineChart("cLat", lines, fmtUs, "Delay and latency");
  put($("latLegend"), lines.map(l => `<span><span class="sw" style="background:${l.color}"></span>${l.name}</span>`).join(""));
  lineChart("cRate", [{name:"calls/s", color:C.a1, get:s => s.rate, fill:true, width:2.2}], fmtR, "Calls per second");
  histChart(); donut();
  put($("shareLegend"), D.nodes.filter(n => n.share > 0).map(n => `<span><span class="sw" style="background:${col(n.id)}"></span>${n.lead ? "lead" : "node "+n.id} ${n.share < 1 ? "&lt;1" : n.share.toFixed(0)}%</span>`).join("") || "<span>no calls yet</span>");
  topo(); boards(); links(); feed();
}

/* kind: live, stale or off */
function status(kind, text, note){
  $("state").className = "pill " + kind;
  if ($("stateText").textContent !== text) $("stateText").textContent = text;
  $("dot").textContent = {live:"✓", stale:"!", off:"✕"}[kind] || "…";
  const old = !!last && kind !== "live", demo = /^demo/i.test(source), b = $("banner"), svg = $("topo");
  $("main").classList.toggle("old", old);
  if (svg.pauseAnimations) old ? svg.pauseAnimations() : svg.unpauseAnimations();
  b.className = "banner " + kind; b.hidden = !note && !demo;
  put(b, note ? note + (old ? ` Showing the last snapshot, ${fmtT(performance.now() - lastNew).replace(/^0m 0?/, "")} old.` : "") : "<b>Demo mode:</b> these numbers come from a simulated cluster, not real boards.");
}

async function tick(){
  const ac = new AbortController(), to = setTimeout(() => ac.abort(), TIMEOUT_MS);
  let bad = "", fresh = false;
  try {
    const r = await fetch("api/frame", {cache: "no-store", signal: ac.signal});
    if (!r.ok) throw new Error("HTTP " + r.status);
    source = r.headers.get("X-Muster-Source") || source || "board";
    $("src").textContent = $("src").title = "source: " + source;
    if (r.status === 204){ fails = 0; status("stale", "waiting for the lead", "<b>No telemetry yet.</b> Is the lead running, built with <code>MUSTER_TELEMETRY 1</code> and sending <code>muster_telemetry_frame()</code>?"); return; }
    const buf = await r.arrayBuffer();
    try { fresh = ingest(decode(buf)); } catch (e) { bad = e.message; throw e; }
    fails = 0;
    if (fresh) lastNew = performance.now();
    if (performance.now() - lastNew > 3000) status("stale", "no new data", "<b>The lead has gone quiet.</b> It may be off or restarting.");
    else status("live", "live");
  } catch (e) {
    console.warn(e);
    if (++fails > 1) bad ? status("off", "unreadable data", `<b>Can't read the snapshot</b> (${bad}). The page and firmware versions may differ.`)
      : status("off", "offline", "<b>Can't reach the dashboard server.</b> Check the board's power and WiFi, or <code>muster dash</code>. Retrying…");
  } finally {
    clearTimeout(to); setTimeout(tick, fails > 5 ? 2000 : POLL_MS);      /* never two requests at once */
  }
  if (fresh){ D = derive(); record(); draw(); }
}

for (const id of ["cLat", "cRate"]){
  const c = $(id), move = e => { const k = charts[id]; if (!k) return; hover = {id, t: k.tAt(e.clientX - c.getBoundingClientRect().left), y: e.clientY + 12}; k.redraw(); };
  c.addEventListener("pointermove", move); c.addEventListener("pointerdown", move);
  for (const ev of ["pointerleave", "pointercancel", "blur"]) c.addEventListener(ev, untip);
  c.addEventListener("keydown", e => {
    const k = charts[id], d = {ArrowLeft:-1, ArrowRight:1}[e.key]; if (e.key === "Escape") untip(); if (!k || !d || !k.rows.length) return;
    e.preventDefault(); const n = k.rows.length - 1; let i = n; if (hover){ i = k.rows.findIndex(s => s.t >= hover.t); i = Math.max(0, Math.min(n, (i < 0 ? n : i) + d)); }
    hover = {id, t: k.rows[i].t}; k.redraw(); });
}
$("theme").onclick = () => { const d = document.documentElement.dataset; d.theme = d.theme === "light" ? "dark" : "light";
  try { localStorage.setItem("muster-theme", d.theme); } catch (e) {} draw(); };
$("calls").onchange = () => { if (D) feed(); };
let raf = 0; addEventListener("resize", () => { cancelAnimationFrame(raf); raf = requestAnimationFrame(draw); });
document.addEventListener("visibilitychange", draw);
sysLight.addEventListener("change", () => { pickTheme(); draw(); });
tick();
</script>
</body>
</html>
)MUSTERDASH";
#endif
