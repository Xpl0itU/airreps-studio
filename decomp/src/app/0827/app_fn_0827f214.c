/*
 * app_fn_0827f214 -- S865 stock function at 0x0827F214.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HM).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 11 global fields); 120 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 26/26 (full).
 * Joint steering drew 8 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Steering drew 9 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827f214__0827f214.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082797fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828176c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0827f214(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827f214;
L0827f214:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14241518u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    r4 = r0;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827f2ac;
L0827f222:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = 0x00000000u;
    }
L0827f22a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 62));
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = 0xFFFFu;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r3 = 0x14241514u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827f2b8;
L0827f244:
    if (r4 != 0) goto L0827f2b0;
L0827f246:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + r2;
    r5 = r7 + 0x00000023u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_081fd5e8(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 109));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Eu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r2 = (r2 >> 3) & 0x00000001u;
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint16_t *)((_frame + 973)) = (uint16_t)r4;
    *(volatile uint8_t *)((_frame + 975)) = (uint8_t)r4;
    r0 = ext_082797fc(r0, r1, r2, r3);
    if (r0 == 0) goto L0827f29a;
L0827f290:
    r1 = 0x060366FBu;
    r0 = 0x0830F840u;
    r2 = r4;
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0827f29a:
    r0 = 0x1424154Cu;
    r2 = 0x000000EFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827f2a6:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827f2ac:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827f22a;
L0827f2b0:
    r1 = 0x060366B5u;
    r0 = 0x0830F840u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0827f2b8:
    if (r5 != 0) goto L0827f2c8;
L0827f2ba:
    r1 = 0x03FFFFF1u;
    r0 = 0x10000016u;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r6 = r0;
    goto L0827f2a6;
L0827f2c8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 72));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131));
    r3 = (r3 & 0x00000012u);
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827f320;
L0827f2ec:
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131)) = (uint8_t)r3;
    r0 = 0x14241591u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    r0 = ext_08283808(r0, r1, r2, r3);
    if (r0 == 0) goto L0827f320;
L0827f30a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x14241591u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x0000003Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000003Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = 0x14241591u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08283798(r0, r1, r2, r3);
L0827f320:
    r0 = 0x1424154Cu;
    r2 = 0x000000EFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    if (r0 != 0) goto L0827f33c;
L0827f32e:
    r2 = 0x060DC747u;
    r3 = 0x0000029Cu;
    r1 = r2 + 0x00000044u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827f33c:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827f3b8;
L0827f340:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x06038468u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 131));
    r0 = 0x0830F840u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x06038444u;
    r0 = 0x0830F840u;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x06038420u;
    r0 = 0x0830F840u;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x060383FBu;
    r0 = 0x0830F840u;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x10000016u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 131));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r1 = r4;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 116));
    r6 = r0;
    if (r3 == 0) goto L0827f3b2;
L0827f38c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = r0 + 0x0000003Au;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 117));
    r3 = (r2 >> 1) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = (r2 & 0x00000001u);
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r1 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000065u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000065u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082797fc(r0, r1, r2, r3);
L0827f3b2:
    r0 = ext_0828176c(r0, r1, r2, r3);
    goto L0827f2a6;
L0827f3b8:
    { int64_t _d = (int64_t)(r4) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FEu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827f3ee;
L0827f3bc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r3;
    r0 = ext_08271d2c(r0, r1, r2, r3);
    r6 = r0;
L0827f3d0:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827f3b2;
L0827f3d6:
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r1 = r4;
    r0 = 0x10000016u;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_0828380c(r0, r1, r2, r3);
    goto L0827f3b2;
L0827f3ee:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827f3d0;
    return r0;
}
