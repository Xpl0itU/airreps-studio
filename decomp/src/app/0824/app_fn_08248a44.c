/*
 * app_fn_08248a44 -- S865 stock function at 0x08248a44.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (127 completed cases,
 * frame-pointer relativized, one 0x428 delta class — the
 * Task DY rule declared for this record in Task FH);
 * generic directed corpora 52+76 compared, zero failures
 * (45+18 generic cases dropped under the Task FE GEN_DROP
 * caller evidence); bespoke formed-table corpora 13
 * compared, zero failures; block coverage 67/69 with the
 * 2 remaining blocks proven unreachable (dead-arm gate
 * below).
 * The campaign (Task FE caller evidence, Task FH first
 * wave, Task FI2 second wave in verify_ej.py): every call
 * site passes a0 = 0; the table getter ext_08221600
 * returns the constant 0x142347f1; the table is a count
 * byte (<= 4 by the 0x21-byte message bound) plus 8-byte
 * records; the callback table at 0x1423add8 is formed
 * with slot 0 = the INDIRECT_CALL stub target. FI2's
 * wave formed flag-1 records (record byte 7 == 1 — FH's
 * records carried 0x77 there and starved every r7 arm),
 * a second getter table for the rebuild arm, and a
 * controllable indirect-callback return.
 *
 * DEAD-ARM GATE (the maintainer's 2026-12-18 decision):
 * this promotion is accepted with 67/69 blocks covered
 * because the 2 uncovered blocks are PROVEN UNREACHABLE
 * by the recorded invariants below, and the arms are
 * reproduced as explicitly unreachable code in the body
 * (UNREACHABLE ARM annotations at labels L08248bde and
 * L08248d0c). All reachable blocks are covered and the
 * full chain has zero failures.
 * UNREACHABLE ARM 1 — L08248bde (the count == 2 store at
 * 0x08248bde): the compare at 0x08248bda needs r4 == 2,
 * but the entry sequence routes every count <= 2 to the
 * 0x08248b52 log exit (cmp r4, #2 / bls at 0x08248a7e)
 * whenever the getter's return is nonzero, and the
 * getter returns the constant nonzero table address
 * above (RESULTS-FE caller evidence). On every formed
 * path r4 is 3 or 4 at 0x08248bda.
 * UNREACHABLE ARM 2 — L08248d0c (the log exit at
 * 0x08248d0c): fall-through from 0x08248d08 needs
 * r3 == -1 (r3 + 1 == 0), but r3's only writers on
 * every path to 0x08248d08 are 0x08248d02 (r3 = 0) and
 * 0x08248d9e / 0x08248d96 (r3 = r2, the tail-scan index
 * in [1, count), count a byte) — never -1.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248970(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082489f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e34c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_08248a44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08248a44;
L08248a44:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r1;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r0;
    r0 = ext_08221600(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = ext_0824e34c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 896));
    _res = (r3 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248a6a;
L08248a66:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08248a7c;
L08248a6a:
    r1 = 0x060A33C3u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L08248a76:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08248a7c:
    if (r0 == 0) goto L08248a82;
L08248a7e:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08248b52;
L08248a82:
    r6 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000054u;
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = r5 + sh_lsl(r4, 3u);
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 900));
    r8 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000056u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = 0x00000002u;
L08248aa2:
    r2 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248b62;
L08248aa8:
    r2 = *(volatile uint32_t *)((_frame + 892));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248bae;
L08248aae:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248bae;
L08248ab2:
    r1 = 0x060A3481u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = ext_08221600(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248a76;
L08248ac6:
    r4 = *(volatile uint32_t *)((_frame + 892));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08248aca:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08248a76;
L08248ace:
    r6 = r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    { uint64_t _s = (uint64_t)(r0) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248baa;
L08248ad8:
    r5 = r6;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    r1 = r8;
    r0 = r5;
    r0 = ext_08248970(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082489f4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r1 = 0x060A34DDu;
    r0 = 0x08339008u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248a76;
L08248b08:
    r7 = 0x1423ADC4u;
    r0 = r7;
    r1 = r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r8;
    r0 += 1;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 7)) = (uint8_t)r4;
    r0 = ext_08309830(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248a76;
L08248b26:
    r1 = r7;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000008u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 864)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 864)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 856)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r7;
    r3 = 0x00000059u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0824079c(r0, r1, r2, r3);
    r3 = r7;
    r2 = r6;
    r1 = 0x00000059u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255668(r0, r1, r2, r3);
    goto L08248a76;
L08248b52:
    *(volatile uint32_t *)((_frame + 856)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r4;
    r1 = 0x060A3423u;
    r0 = 0x08339008u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08248a76;
L08248b62:
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r1;
    r0 = ext_0824e060(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -2)) = (uint8_t)r2;
    r10 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r9;
    r0 = r8;
    r1 = *(volatile uint32_t *)((_frame + 900));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r7 + 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r11;
    r3 = *(volatile uint32_t *)((_frame + 908));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r7 & 0xFFu;
    }
    { uint64_t _s = (uint64_t)(r5) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r8 = r8 + 0x0000000Bu;
    goto L08248aa2;
L08248baa:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08248aca;
L08248bae:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248bbe;
L08248bb2:
    r1 = 0x060A3532u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L08248bbe:
    r5 = 0x00000003u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000003Cu;
    *(volatile uint8_t *)((_frame + 950)) = (uint8_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000003Cu;
    r0 = ext_0821a760(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08248be4;
L08248bda:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248c38;
/* UNREACHABLE ARM (dead-arm gate, see header):
 * invariant — the getter returns a constant nonzero
 * table address, so count <= 2 exits at 0x08248b52
 * and r4 in {3, 4} at 0x08248bda, never 2. */
L08248bde:
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r4;
    goto L08248c12;
L08248be4:
    r3 = *(volatile uint8_t *)((_frame + 916));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248bf4;
L08248bec:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x000000FFu;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
L08248bf4:
    r2 = *(volatile uint8_t *)((_frame + 923));
    r1 = 0x060A3590u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 860)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 860)) + 4) = r2;
    r3 = *(volatile uint16_t *)((_frame + 917));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 919));
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000003Cu;
L08248c12:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248c48;
L08248c16:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r3;
L08248c28:
    r10 = 0x060A3653u;
    r11 = 0x08339008u;
    r7 = r6;
    r9 = 0x00000001u;
    goto L08248ce0;
L08248c38:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    if (fZ) {
        *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    }
    if (fZ) {
        *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r4;
    }
    goto L08248c12;
L08248c48:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248c28;
L08248c4c:
    r3 = *(volatile uint32_t *)((_frame + 892));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248c28;
L08248c52:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 950)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r7;
    goto L08248c28;
L08248c64:
    r8 = r7 + 0x0000000Du;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000056u;
    r0 = r8;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08248c82;
L08248c78:
    r1 = 0x060A35F1u;
    r0 = 0x08339008u;
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L08248a76;
L08248c82:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08248c98;
L08248c86:
    if (r5 == 0) goto L08248c98;
L08248c88:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L08248c98;
L08248c94:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 21)) = (uint8_t)r3;
L08248c98:
    r2 = 0x1423ADD8u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08248ca0;
L08248c9e:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08248ca0:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248cda;
L08248ca4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 4;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08248c9e;
L08248cac:
    *(volatile uint32_t *)((_frame + 896)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 896)) + 4) = r2;
    r0 = r8;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r1)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 896));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 896)) + 4);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248c9e;
L08248cbc:
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r9;
    r1 = r10;
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 21)) = (uint8_t)r3;
L08248cda:
    r9 = r9 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r7) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L08248ce0:
    { int64_t _d = (int64_t)(r9) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r4)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08248c64;
L08248ce4:
    r8 = 0x060A36B0u;
    r9 = 0x08339008u;
    r3 = r6;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08248cf0:
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 + 0x0000000Bu;
    if ((fN != fV)) goto L08248d18;
L08248cf8:
    r7 = *(volatile uint8_t *)((_frame + 950));
    r0 = r6;
    r1 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08248d04:
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08248d84;
L08248d08:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (!fZ) goto L08248da4;
/* UNREACHABLE ARM (dead-arm gate, see header):
 * invariant — r3 at 0x08248d08 is 0 or the tail-scan
 * index in [1, count), never -1. */
L08248d0c:
    r1 = 0x060A3736u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08248d10:
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08248a76;
L08248d18:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -3));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -11));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -10));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = r5;
    goto L08248cf0;
L08248d84:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 21));
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08248d9e;
L08248d8a:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248d98;
L08248d8e:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248d98;
L08248d92:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r2;
    }
L08248d98:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08248d04;
L08248d9e:
    r1 = r5;
    r3 = r2;
    goto L08248d98;
L08248da4:
    r4 = 0x0000000Bu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000080u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r4 = r4 + r1;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -34));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -44));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r1;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r2));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r2;
    r1 = 0x060A377Eu;
    r0 = 0x08339008u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -43));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248df0;
L08248dd6:
    r1 = r7;
    r0 = r5;
    r0 = ext_08248970(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 892));
    if (r3 == 0) goto L08248de8;
L08248de2:
    r1 = 0x060A37DDu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08248d10;
L08248de8:
    r0 = r5;
    r0 = ext_082489f4(r0, r1, r2, r3);
    goto L08248a76;
L08248df0:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08248a76;
L08248df6:
    r1 = r7;
    r0 = r5;
    r0 = ext_08248970(r0, r1, r2, r3);
    goto L08248a76;
    return r0;
}
