/*
 * app_fn_08261b58 -- S865 stock function at 0x08261B58.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08261b58__08261b58.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc3c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ce384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ce548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cffcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d01a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d01e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d029c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d03fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0418(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0528(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddda8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df580(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e1160(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e1dd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e4fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5518(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5678(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5ac8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5bf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5c20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5c70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823d3f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262624(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08266258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826785c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082678b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082679c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826aff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309dc0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08261b58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08261b58;
L08261b58:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081df580(r0, r1, r2, r3);
    r0 = ext_081e5ac8(r0, r1, r2, r3);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x083222E4u;
    r0 = ext_081e5c70(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0528(r0, r1, r2, r3);
    r0 = ext_081ce384(r0, r1, r2, r3);
    r0 = ext_081d6c68(r0, r1, r2, r3);
    r0 = ext_08266258(r0, r1, r2, r3);
    r0 = ext_081e1dd0(r0, r1, r2, r3);
    r0 = ext_0826785c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060BE36Au;
    r0 = 0x0833928Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e1160(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5bf8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5c20(r0, r1, r2, r3);
    r3 = 0x14200000u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = 0x00077000u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r0 = ext_081d029c(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d01e0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0214(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0168(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0214(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d0168(r0, r1, r2, r3);
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08261bd6:
    { int64_t _d = (int64_t)(r4) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08261ce6;
L08261bdc:
    r0 = ext_08309dc0(r0, r1, r2, r3);
    r3 = 0x08000000u;
    r2 = 0x00800000u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = r3 + r2;
    r2 = 0x04000000u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = 0x040243CCu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x14206D20u;
    r1 = 0x14200000u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = r2 + 0xF0000000u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0402F000u;
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    r1 = r1 + 0xF0000000u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00400000u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000000Cu;
    r3 = 0x0101u;
    *(volatile uint8_t *)((_frame + 946)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 958)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r5;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r1;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r1;
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r3;
    r0 = ext_081d0368(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
L08261c5c:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r5 & 0xFFu;
    if (!fZ) goto L08261cf2;
L08261c62:
    { int64_t _d = (int64_t)(r4) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000007u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08261d3a;
L08261c66:
    r0 = ext_081d03fc(r0, r1, r2, r3);
    r0 = ext_08308f80(r0, r1, r2, r3);
    r0 = ext_081cc3c4(r0, r1, r2, r3);
    r0 = ext_081cffcc(r0, r1, r2, r3);
    r0 = ext_081ddda8(r0, r1, r2, r3);
    r0 = ext_081e8c34(r0, r1, r2, r3);
    r0 = ext_0823d3f8(r0, r1, r2, r3);
    r0 = ext_0823c758(r0, r1, r2, r3);
    r0 = ext_081ce548(r0, r1, r2, r3);
    r0 = ext_08262624(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_082678b0(r0, r1, r2, r3);
    r0 = ext_082679c0(r0, r1, r2, r3);
    r3 = 0x14208D38u;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = 0x083222ACu;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x083222D7u;
    r0 = 0x0833928Cu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x01A3u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r3 = 0x0830F113u;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = 0x083222C2u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x083222D7u;
    r0 = 0x0833928Cu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000001A4u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r1 = 0x060BE398u;
    r0 = 0x0833928Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = ext_081e4fc8(r0, r1, r2, r3);
    r0 = ext_0826aff8(r0, r1, r2, r3);
    r0 = ext_081e5678(r0, r1, r2, r3);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5518(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08261ce6:
    r0 = r4;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081d01a4(r0, r1, r2, r3);
    r4 = r4 & 0xFFu;
    goto L08261bd6;
L08261cf2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    if ((!fC || fZ)) goto L08261d0a;
L08261d02:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08261d34;
L08261d06:
    r3 = 0x0000001Eu - r3;
L08261d0a:
    *(volatile uint8_t *)((_frame + 932)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint8_t *)((_frame + 933)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint8_t *)((_frame + 934)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000010u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    *(volatile uint8_t *)((_frame + 935)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_081d0498(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081d0418(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08261c5c;
L08261d34:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L08261d02;
L08261d3a:
    r0 = r4;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081d0458(r0, r1, r2, r3);
    r4 = r4 & 0xFFu;
    goto L08261c62;
    return r0;
}
