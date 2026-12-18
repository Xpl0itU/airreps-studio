/*
 * hf_event_dispatch -- S865 stock function at 0x082115cc (ledger extent 160 bytes).
 *
 * C conversion (Task DO, 2026-12-15) -- hand-written C, promoted to
 * C-semantic under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte identity.
 * Proof (verify_do.py, 2026-12-15): hand translation of the 27-case TBH dispatch at the CO-extended span 2368 bytes (152 blocks; the ledger extent of 160 bytes truncates the dispatcher -- the generated candidate executed into its own literal data). Standard 128-case seeded differential PASS (registers, memory writes and frame-private stack bytes identical); directed corpus of 136 cases (per-case steering x4 variants, out-of-range event ids, deep-block object variants) compared with zero failures; block coverage 152/152.
 * The argument-less calls below are intentional: the function's
 * register traffic includes implicit r0 pass-through values at those
 * call sites; the prototypes in cprobe.h declare them K&R-style so
 * the caller sets up exactly the registers the stock code sets up.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fda96(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820bc84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820dfe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820eac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820f298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082107fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082108c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821092c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082109f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210ae8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211584(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082122d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082123c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212494(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212e8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821315c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082134a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821484c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821b39c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821bc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082522c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082651e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082754a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082773ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288bbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t,
                     uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);

#define R32(a) (*(uint32_t *)(uintptr_t)(a))
#define R16(a) (*(uint16_t *)(uintptr_t)(a))
#define R8(a)  (*(uint8_t *)(uintptr_t)(a))
#define FP(off) ((uint32_t)(uintptr_t)(fr + (off)))
#define F32(off) (*(uint32_t *)(fr + (off)))
#define F16(off) (*(uint16_t *)(fr + (off)))

uint32_t hf_event_dispatch__082115cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t fr[0x30];
    uint32_t ev = a2;              /* r4 */
    unsigned fi;
    for (fi = 0; fi < 0x30; fi++)
        ((volatile uint8_t *)fr)[fi] = 0;
    uint32_t idx = a0 - 0x30000000u;
    uint32_t logret;

    if ((uint32_t)(idx - 2) <= 0x1bu) {
        logret = ext_08308db0(0x08339484u, 0x08310d2du, 0x3efu, 1u,
                              0x083109e1u,
                              R32(0x08310d8cu + (idx - 2) * 4));
    } else {
        ext_08309260(0x08339484u, 0x06075774u, 1u, a0);
        return 0;
    }
    idx -= 2;
    if (idx > 0x1bu)
        return 0;

    switch (idx) {
    case 0: {                                   /* 0x0821164a */
        uint32_t v = R32(0x14233008u);
        if (v != 0)
            ext_08309510(v, 0, 0, 0);
        v = ext_08288c64(R32(ev), 0, 0, 0);
        ext_081fda96(v, 0, 2, a1);
        return 0;
    }
    case 1: {                                   /* 0x082116ec */
        uint32_t r7, r5, obj, r0v;
        F32(0x14) = 0;
        F16(0x18) = 0;
        r7 = ext_0820dfe4(logret, 0, 0, 0);
        r5 = ext_08288c64(R32(ev), 0, 0, 0);
        obj = ext_082107fc(R32(ev), 0, 0, 0);
        if (obj == 0)
            return 0;
        ext_08210b48(obj, 1, 0, 0);
        r0v = ext_082651e4(0, 0, 0, 0);
        if (R8(r0v + 4) != 0)
            ext_08212ca4(R32(obj + 4), 0, 0, 0);
        if ((R32(r7) & 1u) != 0)
            ext_0821315c(r5, 0, 0, 0);
        r0v = ext_081fcb20(0x8801001eu, 0, 0, 0);
        if (r0v == 0 || R32(r0v + 4) != obj)
            r0v = ext_0820ec9c(R32(obj + 0xa4), 0, 0, 0);
        else
            r0v = R8(obj + 0xa8);
        ext_083062e0(FP(0x24), 0xcu, 0x08310984u, r0v);
        r0v = ext_0820e4b2(FP(0x24), 0, 0, 0);
        ext_08288c94(R32(obj + 4), FP(0x24), (uint16_t)r0v, 0);
        ext_0820ed9c(R32(obj + 0xa4), 1, 0, 0);
        fr[0x0c] = 0x0d;
        F32(0x0d) = 0;
        r0v = ext_08213398(R16(obj + 0x12), 0, 0, 0);
        fr[0x0d] = (uint8_t)r0v;
        r0v = ext_0820ec9c(R32(obj + 0xa4), 0, 0, 0);
        fr[0x0f] = (uint8_t)r0v;
        fr[0x10] = 0;
        ext_082134a4(r5, FP(0x0c), 0, 0);
        ext_081fda96(r5, 1, 2, a1);
        r5 = ext_0821f954(r5, FP(0x14), 0, 0);
        if (r5 == 0) {
            ext_08309260(0x08339484u, 0x06075850u, 2u, F16(0x16));
            if (F16(0x16) == 0x47u && F16(0x14) == 0xf000u) {
                fr[0x0b] = 1;
                ext_0826c5e0(0xfc10u, FP(0x0b), 1, 0);
                *(uint64_t *)(fr + 0x1c) =
                    *(uint64_t *)(uintptr_t)0x0830a63eu;
                ext_08275004(FP(0x1c), 0, 0, 0);
                ext_082773ec(r5, 0, 0, 0);
                ext_0820bc84(0x0821082du, 0, 0, 0);
            }
        }
        ext_0821bc78(1, R16(obj + 0x12), 0, 0);
        return 0;
    }
    case 2: {                                   /* 0x0821166c */
        uint32_t r7 = R8(ev + 8);
        uint32_t r5, r8;
        if (r7 != 1) {
            ext_08288bbc(R32(ev), 0, 0, 0);
            return 0;
        }
        r5 = ext_08211584(R32(ev + 4), 0, 0, 0);
        if (r5 == 0)
            return 0;
        R32(r5 + 4) = R32(ev);
        r8 = ext_08288bbc(R32(ev), r7, 0, 0);
        if (r8 != 0) {
            R32(r5 + 4) = 0;
            ext_08309260(0x08339484u, 0x06075808u, r7, a1);
            return 0;
        }
        R8(r5) = (uint8_t)r7;
        ext_0820e4aa(r5 + 8, R32(ev + 4), 6, 0);
        ext_08210bb8(r8, 0, 0, 0);
        r8 = ext_0820eac0(R32(ev + 4), 0x08210bcdu, 0, 0);
        R32(r5 + 0xa4) = r8;
        if (r8 == 0)
            ext_08267e20(0x060757a7u + 0x40u, 0x060757a7u, 0x411u, 0);
        ext_08210f54(r5, 0, 0, 0);
        ext_0820ed9c(R32(r5 + 0xa4), 0, 0, 0);
        return 0;
    }
    case 3: {                                   /* 0x08211854 */
        uint32_t r7, obj, r0v;
        F32(0x1c) = 0;
        F16(0x20) = 0;
        r7 = ext_08288c64(R32(ev), 0, 0, 0);
        obj = ext_082114b8(0, 0, 0, 0);
        if (obj == 0) {
            obj = ext_082107fc(R32(ev), 0, 0, 0);
            if (obj == 0)
                return 0;
        }
        F32(0x24) = 0;
        F16(0x28) = 0;
        ext_0820e4aa(FP(0x24), obj + 8, 6, 0);
        ext_08210b48(obj, 0, 0, 0);
        ext_0820ed9c(R32(obj + 0xa4), 2, 0, 0);
        if ((R16(obj + 0x14) & 2u) != 0) {
            ext_08309260(0x08339484u, 0x060758abu, 0, a1);
            R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) & ~3u);
        }
        R16(obj + 0x12) = 0;
        fr[0x14] = 0x0b;
        fr[0x16] = 0;
        fr[0x18] = 0;
        r0v = ext_08213398(0, 0, 0, 0);
        fr[0x15] = (uint8_t)r0v;
        ext_082134a4(FP(0x24), FP(0x14), 0, 0);
        r0v = ext_081fda96(FP(0x24), 1, 0, a1);
        r0v = ext_08212ec4(r0v, 0, 0, 0);
        if (obj == r0v)
            ext_08212ed0(0, 0, 0, 0);
        if (a1 == 0x03fffff5u)
            ext_0821484c(FP(0x24), 0, 0, 0);
        r0v = ext_0821f954(r7, FP(0x1c), 0, 0);
        if (r0v == 0) {
            ext_08309260(0x08339484u, 0x060758fdu, 2u, F16(0x1e));
            if (F16(0x1e) == 0x47u && F16(0x1c) == 0xf000u)
                ext_082773ec(2, 0, 0, 0);
        }
        r0v = ext_081fcb20(0x88010029u, 0, 0, 0);
        if (r0v == 0)
            return 0;
        if (R32(r0v + 4) != obj)
            return 0;
        ext_081fce0c(0x88010029u, 0, 0, 0);
        return 0;
    }
    case 4: {                                   /* 0x08211974 */
        uint32_t obj, sub, r6v, r0v;
        obj = ext_082107fc(R32(ev), 0, 0, 0);
        if (obj == 0)
            return 0;
        ext_0820ed48(R32(obj + 0xa4), R8(ev + 4), 0, 0);
        R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) | 1u);
        ext_082108c4(obj, 1, 0, 0);
        fr[0x24] = 0;
        r0v = ext_081fdb00(0, 0, 0, 0);
        r6v = r0v;
        r0v = ext_081ff2b0(obj + 8, 0, 0, 0);
        if (R8(0x14232ce8u) != 0) {
            ext_0820ed9c(R32(obj + 0xa4), 3, 0, 0);
            r0v = ext_0820ed9c(R32(obj + 0xa4), 0x82u, 0, 0);
        } else {
            int fall = 1;
            if (r6v == 0x40u) {
                r0v = ext_08277440(r0v, FP(0x24), 0, 0);
                if (r0v == 0 && fr[0x24] != 1) {
                    r0v = ext_08212bc8(0, 0, 0, 0);
                    R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) | 0x80u);
                    fall = 0;
                }
            }
            if (fall) {
                ext_0820ed9c(R32(obj + 0xa4), 3, 0, 0);
                r0v = ext_0820ed9c(R32(obj + 0xa4), 0x82u, 0, 0);
            }
        }
        /* 0x082119d6 */
        r0v = ext_08210ae8(r0v, 0, 0, 0);
        if (r0v > 1u)
            ext_081ff830(0xffu, 0, 0, 0);
        r0v = ext_08211158(0, 0, 0, 0);
        if (r0v == 0)
            r0v = ext_081fcd20(0x88010023u, r0v, 0x64u, 0x082111b1u);
        r0v = ext_08212ec4(r0v, 0, 0, 0);
        if (r0v == 0)
            r0v = ext_08212e8c(obj, 0, 0, 0);
        r0v = ext_0821a174(r0v, 0, 0, 0);
        R16(obj + 0xaa) = (uint16_t)r0v;
        return 0;
    }
    case 5: {                                   /* 0x08211a9e */
        uint32_t handle = R32(ev);
        uint32_t obj, r6v, r0v, tp;
        unsigned i;
        obj = ext_082107fc(handle, 0, 0, 0);
        if (obj == 0)
            return 0;
        r6v = ext_08288c64(handle, 0, 0, 0);
        fr[0x24] = 0x0e;
        fr[0x26] = 0;
        r0v = ext_0820ec9c(R32(obj + 0xa4), 0, 0, 0);
        fr[0x27] = (uint8_t)r0v;
        fr[0x28] = 0;
        ext_082134a4(r6v, FP(0x24), 0, 0);
        R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) & ~3u);
        R8(R32(obj + 0xa4) + 0x0e) =
            (uint8_t)(R8(R32(obj + 0xa4) + 0x0e) & ~0x40u);
        ext_082108c4(obj, 0, 0, 0);
        ext_0820ed9c(R32(obj + 0xa4), 4, 0, 0);
        ext_0820ed48(R32(obj + 0xa4), 0, 0, 0);
        fr[0x1c] = 0;
        r0v = ext_081ff2b0(obj + 8, 0, 0, 0);
        r0v = ext_08277440(r0v, FP(0x1c), 0, 0);
        if (r0v == 0 && fr[0x1c] == 1 &&
            (R16(obj + 0x14) & 0x80u) != 0) {
            r0v = ext_08212bc8(0, 0, 0, 0);
            R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) & ~0x80u);
        }
        if ((R16(obj + 0x14) & 0x100u) != 0) {
            R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) & ~0x100u);
            r0v = ext_082109f4(obj, 0, 0, 0);
        }
        r0v = ext_08210ae8(r0v, 0, 0, 0);
        if (r0v <= 1u)
            r0v = ext_081ff830(0xffu, 1, 0, 0);
        r0v = ext_08210ae8(r0v, 0, 0, 0);
        if (r0v == 0) {
            tp = 0x14232d58u;
            for (i = 0; i < 4; i++) {
                r0v = ext_081ff2b0(tp + 8, 0, 0, 0);
                if (r0v != 0 && (R16(tp + 0x14) & 0x400u) != 0) {
                    R16(tp + 0x14) = (uint16_t)(R16(tp + 0x14) & ~0x400u);
                    ext_082754a0(r0v, FP(0x14), 0, 0);
                }
                tp += 0xac;
            }
        }
        r0v = ext_08212ec4(0, 0, 0, 0);
        if (obj != r0v)
            return 0;
        if (R16(obj + 0x12) != 0)
            return 0;
        tp = 0x14232d58u;
        for (i = 0; i < 4; i++) {
            if ((R16(tp + 0x14) & 1u) != 0 && R16(tp + 0x12) != 0)
                ext_08212e8c(tp, 0, 0, 0);
            tp += 0xac;
        }
        return 0;
    }
    case 6: {                                   /* 0x08211950 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        if (obj == 0)
            return 0;
        R16(obj + 0x0e) = (uint16_t)R32(ev + 4);
        return 0;
    }
    case 7: {                                   /* 0x08211962 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        if (obj == 0)
            return 0;
        R8(obj + 0x10) = R8(ev + 4);
        return 0;
    }
    case 8: {                                   /* 0x08211be4 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint16_t h;
        if (obj == 0)
            return 0;
        ext_082122d0(obj, R8(ev + 4), 0, 0);
        if (R8(ev + 4) == 1)
            R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) | 4u);
        if (R8(ev + 4) == 0)
            return 0;
        if (ext_0820f298(R32(obj + 0xa4), 0, 0, 0) != 0)
            return 0;
        h = R16(obj + 0x14);
        if ((h & 3u) != 3u)
            return 0;
        R16(obj + 0x14) = (uint16_t)(h & ~2u);
        ext_0820ed9c(R32(obj + 0xa4), 0x82u, 0, 0);
        return 0;
    }
    case 9: {                                   /* 0x08211c34 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint16_t h;
        ext_08212388(obj, R8(ev + 4), 0, 0);
        if (R16(obj + 0x12) != 0x40u)
            return 0;
        if (ext_0820f298(R32(obj + 0xa4), 0, 0, 0) != 0)
            return 0;
        h = R16(obj + 0x14);
        ext_0820ed9c(R32(obj + 0xa4), (h & 1u) ? 0x82u : 7u, 0, 0);
        return 0;
    }
    case 10: {                                  /* 0x08211c6e */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint32_t t;
        ext_082123c4(obj, R8(ev + 4), 0, 0);
        t = (uint32_t)((int32_t)(obj - 0x14232d58u) >> 2);
        t = t * 0x2fa0be83u + 0x100u;
        if (ext_081fcb20(t, 0, 0, 0) == 0)
            return 0;
        ext_081fce0c(t, 0, 0, 0);
        return 0;
    }
    case 15: {                                  /* 0x08211d38 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint16_t h = R16(obj + 0x14);
        if ((h & 0x20u) != 0)
            return 0;
        R16(obj + 0x14) = (uint16_t)(h | 0x20u);
        ext_0821b39c(1, obj + 8, 1, 0);
        return 0;
    }
    case 16:                                    /* 0x08211d6a */
        ext_0821092c(R32(ev), R8(ev + 4), ev + 6, R8(ev + 0x47));
        return 0;
    case 17:                                    /* 0x08211d5a */
        ext_0821092c(R32(ev), R8(ev + 4), ev + 6, R8(ev + 0x46));
        return 0;
    case 18: {                                  /* 0x08211c9e */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint32_t buf, r1v;
        ext_08212494(obj, ev, 0, 0);
        if (R8(ev + 6) == 0)
            R8(obj + 0xa2) = R8(ev + 4);
        if ((R16(obj + 0x14) & 0x10u) == 0)
            return 0;
        buf = ext_0820e492(0x8cu, 0, 0, 0);
        r1v = ext_08288c64(R32(ev), 0, 0, 0);
        if (buf == 0)
            return 0;
        ext_0820e4aa(buf, r1v, 6, 0);
        R8(buf + 6) = R8(ev + 4);
        R8(buf + 7) = R8(ev + 5);
        R8(buf + 8) = R8(ev + 6);
        R8(buf + 9) = R8(ev + 7);
        R8(buf + 0x0a) = R8(ev + 8);
        R16(buf + 0x0c) = R16(ev + 0x0a);
        R8(buf + 0x4f) = 0;
        ext_0820e4aa(buf + 0x0e, ev + 0x0c, 0x40u, 0);
        ext_082522c0(0xf8122004u, buf, 0x8cu, 0);
        ext_0820e486(buf, 0, 0, 0);
        return 0;
    }
    case 19: {                                  /* 0x08211dd6 */
        uint32_t buf = ext_0820e492(0x8cu, 0, 0, 0);
        uint32_t obj, r0v;
        if (buf != 0) {
            uint32_t r1v = ext_08288c64(R32(ev), 0, 0, 0);
            ext_0820e4aa(buf, r1v, 6, 0);
            R8(buf + 6) = R8(ev + 4);
            ext_082522c0(0xf8122003u, buf, 0x8cu, 0);
            ext_0820e486(buf, 0, 0, 0);
        }
        obj = ext_082107fc(R32(ev), 0, 0, 0);
        ext_081fcb20(0x88010029u, 0, 0, 0);
        if (R8(ev + 4) != 0)
            return 0;
        r0v = ext_081fcb20(0x88010029u, 0, 0, 0);
        if (r0v == 0)
            return 0;
        if (R32(r0v + 4) != obj)
            return 0;
        ext_081fce0c(0x88010029u, 0, 0, 0);
        return 0;
    }
    case 20: {                                  /* 0x08211d70 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        R8(obj + 0xa8) = R8(ev + 4);
        if (ext_081fcb20(0x8801001eu, 0, 0, 0) != 0)
            return 0;
        ext_081fcd20(0x8801001eu, obj, 0x50u, 0x08210ef1u);
        return 0;
    }
    case 22: {                                  /* 0x08211d1a */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint16_t h;
        if (obj == 0)
            return 0;
        h = R16(obj + 0x0e);
        if (R8(ev + 4) != 0)
            h = (uint16_t)(h | 8u);
        else
            h = (uint16_t)(h & ~8u);
        R16(obj + 0x0e) = h;
        return 0;
    }
    case 23: {                                  /* 0x08211d98 */
        uint32_t obj = ext_082107fc(R32(ev), 0, 0, 0);
        uint32_t buf;
        if (obj == 0)
            return 0;
        if ((R16(obj + 0x14) & 0x10u) == 0)
            return 0;
        buf = ext_0820e492(0x8cu, 0, 0, 0);
        R16(obj + 0x14) = (uint16_t)(R16(obj + 0x14) & ~0x10u);
        if (buf == 0)
            return 0;
        ext_0820e4aa(buf, obj + 8, 6, 0);
        R8(buf + 0x4f) = 1;
        ext_082522c0(0xf8122004u, buf, 0x8cu, 0);
        ext_0820e486(buf, 0, 0, 0);
        return 0;
    }
    case 24: {                                  /* 0x08211a3a */
        uint32_t handle = R32(ev);
        uint32_t obj = ext_082107fc(handle, 0, 0, 0);
        uint32_t sub, r4v;
        if (obj == 0)
            return 0;
        sub = R32(obj + 0xa4);
        if (R8(ev + 4) == 1) {
            r4v = ext_08288c64(handle, 0, 0, 0);
            fr[0x24] = 0x0e;
            fr[0x26] = 1;
            fr[0x27] = (uint8_t)ext_0820ec9c(R32(obj + 0xa4), 0, 0, 0);
            fr[0x28] = 0;
            ext_082134a4(r4v, FP(0x24), 0, 0);
            R8(sub + 0x0e) = (uint8_t)(R8(sub + 0x0e) | 0x40u);
            ext_0820ed9c(R32(obj + 0xa4), 5, 0, 0);
        } else {
            R8(sub + 0x0e) = (uint8_t)(R8(sub + 0x0e) & ~0x40u);
            ext_0820ed9c(R32(obj + 0xa4), 6, 0, 0);
        }
        return 0;
    }
    case 25: {                                  /* 0x08211e1c */
        uint32_t v = R32(ev + 4);
        uint32_t r0v, r7, base, cidx;
        ext_0820e48e(FP(0x24), 0, 2, 0);
        r0v = ext_0820e4b2(v, 0, 0, 0);
        ext_08309260(0x08339484u, 0x06075959u, 1u, (uint16_t)r0v);
        r0v = ext_0820e4ae(v, 0x083109d2u,
                           ext_081cb184(0x083109d2u, 0, 0, 0), 0);
        r7 = r0v;
        if (r0v != 0) {
            r0v = ext_0820e4ae(v, 0x083109d8u,
                               ext_081cb184(0x083109d8u, 0, 0, 0), 0);
            if (r0v != 0)
                goto alloc_part;
            r7 = 1;
        }
        base = r7 ? 0x083109d8u : 0x083109d2u;
        cidx = (uint8_t)ext_081cb184(base, 0, 0, 0);
        for (;;) {
            uint32_t d = (uint8_t)(R8(v + cidx) - 0x20u);
            if (d > 0x1du)
                break;
            if (((0x24000001u >> d) & 1u) == 0)
                break;
            cidx = (uint8_t)(cidx + 1);
        }
        fr[0x24] = R8(0x08310d4cu + r7 * 8);
        if (fr[0x24] == 2) {
            ext_08309260(0x08339484u, 0x06075990u, 1u, 0);
            r0v = ext_0820e4b6(v + cidx, 1, 0, 0);
            fr[0x25] = (uint8_t)r0v;
        }
    alloc_part: {
            uint32_t handle = R32(ev);
            uint32_t buf = ext_0820e492(0x8cu, 0, 0, 0);
            uint32_t r1v = ext_08288c64(handle, 0, 0, 0);
            if (buf == 0)
                return 0;
            if (fr[0x24] == 2) {
                ext_0820e4aa(buf, r1v, 6, 0);
                R8(buf + 6) = fr[0x25];
                ext_082522c0(0xf8122006u, buf, 0x8cu, 0);
            }
            ext_0820e486(buf, 0, 0, 0);
            return 0;
        }
    }
    case 27: {                                  /* 0x08211eec */
        uint32_t obj;
        if (R8(ev + 5) == 0)
            return 0;
        obj = ext_082107fc(R32(ev), 0, 0, 0);
        if (obj == 0)
            return 0;
        R8(obj + 0x11) = (uint8_t)(R8(obj + 0x11) | R8(ev + 4));
        return 0;
    }
    default:                                    /* 11-14, 21, 26 */
        return 0;
    }
}
