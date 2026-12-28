/*
 * app_fn_082128A4 -- S865 stock function at 0x082128A4.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x82114b8, ret0x8211f48, ret0x82124a4; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082128a4__082128a4.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211f48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082124a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082128a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082128a4;
L082128a4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_08211f48(r0, r1, r2, r3);
    if (r0 == 0) goto L08212908;
L082128b2:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_082114b8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08212908;
L082128bc:
    r0 = 0x00000FF0u;
    r0 = ext_082124a4(r0, r1, r2, r3);
    if (r0 != 0) goto L08212908;
L082128c6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08212908;
L082128cc:
    r2 = 0x08310E5Au;
    r3 = r5;
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r2 = r0 & 0xFFFFu;
    r0 = r6;
    r0 = ext_08288c94(r0, r1, r2, r3);
    r0 = 0x88010029u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    if (r0 == 0) goto L082128f8;
L082128f2:
    r0 = 0x88010029u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
L082128f8:
    if (r5 == 0) goto L08212908;
L082128fa:
    r3 = 0x082121A5u;
    r0 = 0x88010029u;
    r2 = 0x000003E8u;
    r1 = r4;
    r0 = ext_081fcd20(r0, r1, r2, r3);
L08212908:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
