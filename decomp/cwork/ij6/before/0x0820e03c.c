/*
 * app_fn_0820E03C -- S865 stock function at 0x0820E03C.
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
 * Joint steering drew 1 case(s) (1 passed) with assignments over ret0x81fdb34; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 80 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0820e03c__0820e03c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fda92(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281dac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6876(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0820e03c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820e03c;
L0820e03c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r0 = ext_081fdb34(r0, r1, r2, r3);
    if (r0 == 0) goto L0820e0ae;
L0820e04c:
    if (r4 == 0) goto L0820e0ae;
L0820e04e:
    r2 = 0x04E2u;
    r3 = r2 ? (r6 / r2) : 0;
    r1 = sh_lsl(r3, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r6 - r2 * r3;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    if (r5 != 0) goto L0820e0a0;
L0820e064:
    r0 = ext_081fda92(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 1000)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r5;
    r0 = ext_08281dac(r0, r1, r2, r3);
    r3 = r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = r4;
    r0 = ext_082e6876(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06071AC3u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 980)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r3;
    r3 = *(volatile uint16_t *)((_frame + 1004));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 1000));
    r0 = ext_08309260(r0, r1, r2, r3);
L0820e09a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820e09c:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820e0a0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r1 = r5;
    r0 = r4;
    r0 = ext_082e6876(r0, r1, r2, r3);
    goto L0820e09a;
L0820e0ae:
    r0 = 0x03FFFFF1u;
    goto L0820e09c;
    return r0;
}
