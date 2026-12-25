/*
 * app_fn_0821de9c -- S865 stock function at 0x0821DE9C.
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
 * instruction stream (27 pointer-arg accesses, 9 arg fields, 0 global fields); 82 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1); per-callsite callret-object return buffers (M1); pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0821de9c__0821de9c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_0821de9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821de9c;
L0821de9c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = r1;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r7 = r0;
    if (r5 != 0) goto L0821deb8;
L0821deae:
    r1 = r5;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
L0821deb8:
    r1 = 0x0608124Du;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L0821ded8;
L0821dec6:
    if (r4 == 0) goto L0821ded8;
L0821dec8:
    if (r6 != 0) goto L0821dede;
L0821deca:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    if (r1 == 0) goto L0821ded8;
L0821dece:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L0821ded8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821dede:
    r1 = r6;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821df00;
L0821deea:
    r1 = r6;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821df00;
L0821def6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
    goto L0821ded8;
L0821df00:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 125));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 124));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 127));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 132));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 162));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint16_t)r3;
    r1 = r5 + 0x0000004Cu;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000001Au;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = r6;
    r0 = ext_0821f954(r0, r1, r2, r3);
    if (r0 != 0) goto L0821df56;
L0821df4a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = r4 + 0x00000014u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L0821df56:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    }
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = sh_lsl(r3, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821df7a;
L0821df6c:
    r3 = (r3 & ~0x00000020u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
L0821df7a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000034u;
    r0 = r6;
    r0 = ext_08218f68(r0, r1, r2, r3);
    if (r0 == 0) goto L0821df9c;
L0821df8a:
    r3 = *(volatile uint16_t *)((_frame + 988));
    r2 = (r3 & 0x0000FF00u);
    { int64_t _d = (int64_t)(r2) - (0x0000A000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000A000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x000000FFu;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
L0821df9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 126));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x06081291u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = 0x08339484u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821ded8;
    return r0;
}
