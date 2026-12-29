/*
 * app_fn_08272514 -- S865 stock function at 0x08272514.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GW);
 * 100 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 28/28 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 14 case(s); steering drew 7 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_08272514__08272514.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd680(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279a98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08272514(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272514;
L08272514:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = r1;
    r7 = r2;
    r5 = r3;
    r0 = 0x0830F803u;
    r3 = r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604A3E5u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 == 0) goto L08272590;
L08272530:
    r3 = (r4 & 0xFF000000u);
    { int64_t _d = (int64_t)(r3) - (0x14000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x14000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    r3 = r4;
    if (!fZ) goto L08272560;
L08272540:
    r1 = 0x0604A397u;
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r4;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r3;
    r0 = ext_08271d2c(r0, r1, r2, r3);
    r1 = 0x03FFFFF3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827255c:
    r0 = 0x1000000Eu;
    goto L08272588;
L08272560:
    r1 = 0x0604A350u;
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D637Bu;
    r3 = 0x048Eu;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
L08272588:
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
    goto L082726b0;
L08272590:
    r3 = 0x0C01033Eu;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082725b0;
L08272596:
    r3 = 0x14FFFF01u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082725e8;
L0827259c:
    r3 = 0x0C002013u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082726c0;
L082725a4:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r2 = r6;
    r1 = r0;
    goto L0827255c;
L082725b0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x1000000Fu;
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    goto L08272588;
L082725e8:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0x0604A30Cu;
    r0 = 0x0830F803u;
    r8 = 0x03FFFFF2u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r0 = ext_081fd680(r0, r1, r2, r3);
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = r6;
    r0 = ext_08282250(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L082726b0;
L0827261a:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082726b8;
L0827261e:
    r1 = 0x0604A282u;
    r0 = 0x0830F803u;
    r2 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 976));
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 980));
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r3 = *(volatile uint16_t *)((_frame + 982));
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r6;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r6;
    r0 = ext_08271d9c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r6;
    if (!fZ) goto L08272674;
L08272664:
    r2 = 0x060D63EBu;
    r3 = 0x04C9u;
    r1 = r2 + 0x00000049u;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272674:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281984(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0827268e;
L08272680:
    r2 = 0x060D6456u;
    r3 = 0x04CFu;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827268e:
    r0 = r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r0 = ext_08279a98(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L082726b0;
L082726a0:
    r2 = 0x060D64A4u;
    r3 = 0x04D1u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082726b0:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082726b8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
    goto L08272674;
L082726c0:
    r4 = (r4 & 0xFF000000u);
    { int64_t _d = (int64_t)(r4) - (0x14000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x14000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082726da;
L082726ca:
    r2 = 0x060D650Fu;
    r3 = 0x04D5u;
    r1 = r2 + 0x00000049u;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082726da:
    { int64_t _d = (int64_t)(r7) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000013u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082726ee;
L082726de:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r2;
    }
    goto L0827255c;
L082726ee:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082726f8;
L082726f2:
    r1 = 0x03FFFFF5u;
    r2 = r5;
    goto L0827255c;
L082726f8:
    r2 = 0x060D65ACu;
    r4 = 0x03FFFFF1u;
    r3 = 0x04E3u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082726b0;
    return r0;
}
