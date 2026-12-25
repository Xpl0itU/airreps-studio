/*
 * app_fn_082f3290 -- S865 stock function at 0x082F3290.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (7 pointer-arg accesses, 5 arg fields, 0 global fields); 58 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f3290__082f3290.c.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_082f3290(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f3290;
L082f3290:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f32b0;
L082f329a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    if (r2 == 0) goto L082f32fe;
L082f329e:
    r12 = 0x00000001u;
L082f32a2:
    r7 = r0 + 0x00000040u;
    r8 = 0x083363B0u;
    r6 = r8 + 0x00000020u;
    goto L082f32ba;
L082f32b0:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 60));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (!fZ) goto L082f32a2;
L082f32b8:
    goto L082f32fe;
L082f32ba:
    r1 = r7 + 0x0000000Cu;
    r2 = r7;
    r0 = r8;
L082f32c2:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    r10 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r9 = 0x00000000u - r3;
    r10 = (uint32_t)((int32_t)r10 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r9 >> 16)) >> 16));
    r9 = r10 << (0x00000001u & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r9;
    r5 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r4 = (uint32_t)((int32_t)r5 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r3 >> 16)) >> 16));
    r3 = sh_lsl(r4, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f32c2;
L082f32f6:
    { uint64_t _s = (uint64_t)(r7) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (!fZ) goto L082f32ba;
L082f32fe:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    r10 = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
