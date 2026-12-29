/*
 * app_fn_082705bc -- S865 stock function at 0x082705BC.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GU);
 * 65 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 18/18 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 3 case(s); steering drew 7 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_082705bc__082705bc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082853de(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082705bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082705bc;
L082705bc:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r0 = r2;
    r5 = r1;
    r4 = r2;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r7 = r0;
    if (r6 != 0) goto L08270624;
L082705d2:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    if (r2 == 0) goto L08270612;
L082705d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    r8 = 0x03FFFFF2u;
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint8_t)r3;
    r6 = r2;
L082705e6:
    if (r6 == 0) goto L0827060c;
L082705e8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 + sh_lsl(r3, 2u);
    r0 = ext_082853de(r0, r1, r2, r3);
    r2 = r7;
    r1 = r0;
    r0 = r4;
    r0 = ext_08270510(r0, r1, r2, r3);
    r0 = (r0 & ~0x00000008u);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0xFFFFFFFFu;
    if (!fZ) goto L082705e6;
L0827060c:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08270612:
    r1 = 0x060430B2u;
L08270614:
    r0 = 0x0830F809u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r1 = 0x03FFFFF1u;
L0827061c:
    r0 = r4;
    r0 = ext_08270548(r0, r1, r2, r3);
    goto L0827060c;
L08270624:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270678;
L08270628:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    if (r2 == 0) goto L08270674;
L0827062c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Eu;
    *(volatile uint32_t *)((_frame + 976)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 990));
    r2 = *(volatile uint32_t *)((_frame + 992));
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Eu;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint8_t)r3;
    if (r3 != 0) goto L08270666;
L0827065e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint16_t)r3;
L08270666:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0827060c;
L0827066c:
    r0 = r4;
    r0 = ext_08279ea8(r0, r1, r2, r3);
    goto L0827060c;
L08270674:
    r1 = 0x0604306Cu;
    goto L08270614;
L08270678:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827060c;
L0827067c:
    r1 = 0x06044D56u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x0830F809u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L0827061c;
    return r0;
}
