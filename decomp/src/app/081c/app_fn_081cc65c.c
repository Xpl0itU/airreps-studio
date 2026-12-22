/*
 * app_fn_081CC65C -- S865 stock function at 0x081CC65C.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FX, formed-input at stratum scale):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * Joint steering drew 1 case(s) (1 passed) with assignments over glob0x142090f4; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 38 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_081cc65c__081cc65c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc4e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cc568(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cc5f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083099e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081cc65c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cc65c;
L081cc65c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142090F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r0;
    r6 = r1;
    if (r3 != 0) goto L081cc678;
L081cc668:
    r0 = ext_0830a150(r0, r1, r2, r3);
    r1 = 0x0400087Du;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cc4e8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L081cc678:
    { int64_t _d = (int64_t)(r5) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Cu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cc6c0;
L081cc67c:
    if (r6 == 0) goto L081cc6c0;
L081cc67e:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = 0x142090F8u;
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 3))) = (uint32_t)r2;
    r3 = r3 + sh_lsl(r5, 3u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r5;
    r0 = ext_081cc568(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r4 = r0;
    r0 = r5;
    r0 = ext_081cc5f4(r0, r1, r2, r3);
    r4 = (r4 | r0);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0830a150(r0, r1, r2, r3);
    r0 = r5;
    r4 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    r0 = ext_083099e0(r0, r1, r2, r3);
L081cc6ba:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cc6c0:
    r4 = ~0x00000001u;
    goto L081cc6ba;
    return r0;
}
