/*
 * app_fn_082ce68c -- S865 stock function at 0x082CE68C.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (7 pointer-arg accesses, 2 arg fields, 6 global fields); 51 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 21/21 (full).
 * Joint steering drew 7 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082ce68c__082ce68c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d18d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ce68c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ce68c;
L082ce68c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14242DCCu;
    r7 = 0x060CA29Au;
    r4 = r0;
    r6 = r5;
L082ce698:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r4;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 != 0) goto L082ce6b6;
L082ce6b0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ce6b2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ce6b6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ce6d6;
L082ce6bc:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ce70c;
L082ce6c0:
    if (r3 != 0) goto L082ce708;
L082ce6c2:
    r2 = 0x7530u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082ce698;
L082ce6d6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 642));
    r0 = ext_082ce430(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ce6b0;
L082ce6e4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_082d189e(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x000003E8u;
    r2 = r2 + 0x00000298u;
    r0 = ext_082d18d0(r0, r1, r2, r3);
    r0 = r4 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082ce708:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ce6b2;
L082ce70c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = (r1 | 0x000000EAu);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d261e(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L082ce758;
L082ce724:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 641)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 640)) = (uint8_t)r3;
L082ce736:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 664));
    if (r3 == 0) goto L082ce754;
L082ce742:
    r0 = r0 + 0x00000298u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r1 = 0x060CA382u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ce754:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ce6b2;
L082ce758:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000075u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ce736;
L082ce76c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    r2 = 0x00000075u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsr(r1, 0x00000005u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L082ce792;
L082ce784:
    r0 = r8;
    r1 = 0x060CA2E5u;
    r2 = r8;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r7;
    goto L082ce736;
L082ce792:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ce708;
L082ce7a6:
    r0 = r7;
    r1 = 0x060CA335u;
    r2 = r7;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
    goto L082ce736;
    return r0;
}
