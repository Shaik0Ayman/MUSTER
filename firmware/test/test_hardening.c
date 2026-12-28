/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2026 The Muster contributors */
/* test_hardening.c - one board at a time, fed hand-made messages.
 *
 * The far side is not a real board: each test injects exact frames and reads
 * what the board under test sends back, which reaches states two healthy
 * boards rarely get into (a reboot between two calls, a hostile sender, an
 * 8-bit call ID coming round again). Frames are bigger than MUSTER_MAX_MSG
 * here, as on an AVR with a 64-byte link.                                  */
#define MUSTER_MAX_MSG 40
#define MUSTER_MAX_FRAME 64
#define MUSTER_TELEMETRY 1
#define MUSTER_IMPLEMENTATION
#include "muster.h"
#include "rig.h"

enum { T_COUNT = 1, T_FAR = 2, T_SPAWN = 3 };   /* T_FAR: held by workers only */

/* ------------------------------------------------------ the fake far side */
#define QN 64
typedef struct { uint8_t len, b[MUSTER_MAX_FRAME]; } raw;
static raw      in[QN], out[QN];
static unsigned in_h, in_t, out_n;

static int tx(muster_link *l, uint8_t dst, const uint8_t *f, uint16_t n)
{
    (void)l; (void)dst;
    if (out_n < QN) { out[out_n].len = (uint8_t)n; memcpy(out[out_n].b, f, n); out_n++; }
    return 0;
}
static uint16_t rx(muster_link *l, uint8_t *src, uint8_t *f, uint16_t cap)
{
    raw *r = &in[in_h % QN];
    (void)l; (void)cap;
    if (in_h == in_t) return 0;
    in_h++;
    *src = r->b[3];
    memcpy(f, r->b, r->len);
    return r->len;
}
static muster_link link_ = { 64, 500, tx, rx, 0, 0 };
static muster_t    M;

static void inject(uint8_t type, uint8_t src, uint8_t dst, const uint8_t *body, uint8_t n)
{
    raw *r = &in[in_t++ % QN];
    r->b[0] = dst; r->b[1] = F_LAST; r->b[2] = type; r->b[3] = src; r->b[4] = dst;
    if (n) memcpy(r->b + 5, body, n);
    r->len = (uint8_t)(5 + n);
}
static void join(uint8_t src, uint32_t uid, uint32_t resident)
{
    uint8_t b[16]; muster_wbuf w;
    muster_w_init(&w, b, sizeof b);
    muster_put_u8(&w, MUSTER_PROTO_VERSION); muster_put_u8(&w, 1); muster_put_u8(&w, 0);
    muster_put_u16(&w, 512); muster_put_u16(&w, 240);
    muster_put_u32(&w, resident); muster_put_u32(&w, uid); muster_put_u8(&w, 0);
    inject(M_JOIN, src, MUSTER_BROADCAST, b, (uint8_t)w.n);
}
static void beat(uint8_t src, uint8_t dst) { uint8_t b[2] = {0, 0}; inject(M_BEAT, src, dst, b, 2); }
static void call(uint8_t src, uint8_t dst, uint8_t id, uint8_t task, uint8_t arg, uint8_t n)
{
    uint8_t b[59];
    memset(b, arg, sizeof b);
    b[0] = src; b[1] = id; b[2] = task;
    inject(M_CALL, src, dst, b, (uint8_t)(3 + n));
}
static void result(uint8_t src, uint8_t dst, uint8_t id, uint8_t val, uint8_t n)
{
    uint8_t b[59];
    memset(b, val, sizeof b);
    b[0] = id; b[1] = MUSTER_OK;
    inject(M_RESULT, src, dst, b, (uint8_t)(2 + n));
}
/* last message of `type` sent to `dst` since out_n was cleared */
static const raw *sent(uint8_t type, uint8_t dst)
{
    unsigned i;
    for (i = out_n; i-- > 0;)
        if (out[i].b[2] == type && out[i].b[0] == dst) return &out[i];
    return 0;
}
static void poll(void) { out_n = 0; muster_poll(&M); }

/* ------------------------------------------------------------- tasks */
static uint8_t runs;
static int8_t  spawned;
static int16_t tr_count(const uint8_t *a, uint16_t len, uint8_t *ret, uint16_t cap)
{
    (void)a; (void)len; (void)cap;
    ret[0] = ++runs;                         /* like a sensor: a new answer every run */
    return 1;
}
static int16_t tr_spawn(const uint8_t *a, uint16_t len, uint8_t *ret, uint16_t cap)
{
    (void)a; (void)len; (void)ret; (void)cap;
    g_now += 5;
    spawned = muster_call_async(&M, T_FAR, 0, 0);
    return 0;
}
static int retries;
static void on_event(uint8_t ev, uint8_t a, uint8_t b, void *user)
{
    (void)b; (void)user;
    if (ev == MUSTER_EV_RETRY && a == T_FAR) retries++;
}

static void lead(void)
{
    g_now = 1000; in_h = in_t = out_n = 0; runs = 0; retries = 0; spawned = -1;
    muster_begin(&M, 0, 1, 1, 512, 240, 0, &link_, now_ms);
    muster_register_task(&M, T_COUNT, tr_count, 1);
    muster_register_task(&M, T_SPAWN, tr_spawn, 1);
    muster_on_event(&M, on_event, 0);
    poll();
}

int main(void)
{
    uint8_t buf[64], id1, id2; uint16_t n; int8_t h, h2, st; int i; const raw *r;

    printf("\nhardening tests - hand-made frames\n\n");
    printf("1. a message bigger than MUSTER_MAX_MSG in one frame\n");
    lead();
    join(5, 5, 0); join(6, 6, 1ul << T_FAR); poll();
    call(5, 0, 1, T_FAR, 0xEE, 56); poll();
    CHECK(!M.pend[1].used, "an oversized CALL does not write past the lead's argument buffer");
    r = sent(M_RESULT, 5);
    CHECK(r && r->b[6] == (uint8_t)MUSTER_ERR, "...and is answered with ERR");
    h = muster_call_async(&M, T_FAR, 0, 0);
    result(6, 0, M.pend[h].call_id, 0x11, 57); poll();
    n = 0; st = muster_result(&M, h, buf, sizeof buf, &n);
    CHECK(st == MUSTER_ERR, "an oversized RESULT is an error, not a truncated OK");

    printf("2. a worker reboots and its call IDs start again\n");
    lead();
    join(5, 5, 0); poll();
    call(5, 0, 0, T_COUNT, 7, 1); poll();
    r = sent(M_RESULT, 5);
    CHECK(r && r->b[7] == 1, "first call is answered");
    call(5, 0, 0, T_COUNT, 7, 1); poll();
    r = sent(M_RESULT, 5);
    CHECK(r && r->b[7] == 1 && runs == 1, "a resend gets the same answer");
    join(5, 5, 0); poll();
    call(5, 0, 0, T_COUNT, 7, 1); poll();
    r = sent(M_RESULT, 5);
    CHECK(r && r->b[7] == 2, "after a reboot the same call ID is a new call, not a cached answer");

    lead();
    join(6, 6, 1ul << T_FAR); join(5, 5, 0); poll();
    call(5, 0, 0, T_FAR, 0xA1, 1); poll();
    r = sent(M_CALL, 6); id1 = r ? r->b[6] : 0;
    join(5, 5, 0); call(5, 0, 0, T_FAR, 0xB2, 1); poll();
    r = sent(M_CALL, 6); id2 = r ? r->b[6] : id1;
    CHECK(r && r->b[8] == 0xB2 && id2 != id1, "a call made after a reboot is placed although the old one is pending");
    result(6, 0, id1, 0xA1, 1); poll();
    CHECK(!sent(M_RESULT, 5), "the answer to the call from before the reboot is not relayed");
    result(6, 0, id2, 0xB2, 1); poll();
    r = sent(M_RESULT, 5);
    CHECK(r && r->b[7] == 0xB2, "the answer to the new one is");

    printf("3. 8-bit call IDs come round again\n");
    lead();
    join(6, 6, 1ul << T_FAR); poll();
    h = muster_call_async(&M, T_FAR, 0, 0);
    for (i = 0; i < 255; i++) {
        h2 = muster_call_async(&M, T_COUNT, 0, 0);
        muster_result(&M, h2, buf, sizeof buf, &n);
    }
    h2 = muster_call_async(&M, T_FAR, 0, 0);
    result(6, 0, M.pend[h2].call_id, 0x22, 1); poll();
    CHECK(muster_result(&M, h, buf, sizeof buf, &n) == MUSTER_PENDING &&
          muster_result(&M, h2, buf, sizeof buf, &n) == MUSTER_OK,
          "a new call never shares the ID of one still in flight");

    muster_begin(&M, 5, 0, 1, 512, 240, 0, &link_, now_ms);      /* now a worker */
    muster_register_task(&M, T_COUNT, tr_count, 1);
    runs = 0; in_h = in_t = 0;
    {
        uint8_t ack[6] = {MUSTER_PROTO_VERSION, MUSTER_ACK_OK, 5, 0, 0, 0};
        inject(M_ACK, 0, 5, ack, 6); poll();
    }
    call(0, 5, 9, T_COUNT, 0, 0); poll();
    g_now += MUSTER_CALL_TIMEOUT_MS;
    call(0, 5, 9, T_COUNT, 0, 0); poll();
    CHECK(runs == 1, "a resend is answered from the cache");
    for (i = 0; i < 100; i++) { g_now += 500; beat(0, 5); poll(); }
    call(0, 5, 9, T_COUNT, 0, 0); poll();
    CHECK(M.joined && runs == 2, "the same ID and arguments a minute later are a new call");

    printf("4. a board that took a dead board's ID\n");
    lead();
    join(5, 0xAAAA, 0); poll();
    join(5, 0xBBBB, 0); poll();
    CHECK(muster_node_by_id(&M, 5)->uid == 0xAAAAu, "while the first board lives it keeps the ID");
    for (i = 0; i < 10; i++) { g_now += 200; join(5, 0xBBBB, 0); poll(); }
    CHECK(muster_node_by_id(&M, 5)->uid == 0xBBBBu,
          "the newcomer's JOINs do not keep the dead board alive: it gets the ID");

    printf("5. reserved node IDs\n");
    lead();
    join(MUSTER_BROADCAST, 1, 1ul << T_FAR); join(MUSTER_NO_NODE, 2, 1ul << T_FAR); poll();
    CHECK(muster_alive_count(&M) == 1, "a JOIN from 0xFF or 0xFE is ignored");

    printf("6. a call made by a task during failover\n");
    lead();
    join(6, 6, 1ul << T_FAR); join(7, 7, 1ul << T_SPAWN); poll();
    M.nodes[0].clock_mhz = 1; M.cost[T_SPAWN] = 1000;      /* node 7 wins T_SPAWN */
    h = muster_call_async(&M, T_SPAWN, 0, 0);
    CHECK(sent(M_CALL, 7) != 0, "the task goes to the worker");
    for (i = 0; i < 8 && spawned < 0; i++) { g_now += 100; beat(6, 0); poll(); }
    CHECK(spawned > h && retries == 0, "its failover run on the lead starts a call, which is not retried at once");

    printf("7. telemetry event numbers wrap\n");
    lead();
    M.tel.ev_seq = 0xFFFE;
    for (i = 0; i < 4; i++) m_event(&M, MUSTER_EV_JOINED, (uint8_t)i, 0);
    for (i = 0; i < 4; i++) m_event(&M, MUSTER_EV_JOINED, (uint8_t)i, 0);
    {
        static uint8_t f[MUSTER_TEL_FRAME_MAX];
        n = muster_telemetry_frame(&M, f, sizeof f);
        CHECK(n && f[n - 2 - 9 * MUSTER_TEL_EVENTS - 1] == MUSTER_TEL_EVENTS,
              "a snapshot just after the wrap still carries every recent event");
    }
    return rig_done();
}
