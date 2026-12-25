/*
 * app_fn_0834f110 -- S865 stock function at 0x0834F110.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834f110__0834f110.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083635d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836361c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0834f110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834f110;
L0834f110:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x101Cu;
    r7 = 0x04025B98u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint32_t *)((_frame + 944)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r1;
    r6 = r2;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834f210;
L0834f12a:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834f130:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r1 = r0;
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r0 = ext_08366578(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    r1 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r0);
    r2 = r2 - r0 * r1;
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 2));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r11;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 2)) = (uint16_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 12));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 4));
    r12 = (uint32_t)(uintptr_t)(_frame + 928);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    r12 += 8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12)) = (uint16_t)r2;
    r12 += 2;
    r2 = sh_lsr(r2, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12)) = (uint8_t)r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    _ea = (uintptr_t)r3;
    r0 = *(volatile uint32_t *)((uint8_t *)_ea + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)_ea + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)_ea + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)_ea + 12);
    r0 = ext_083635d8(r0, r1, r2, r3);
    lr_ = 0x00000002u;
    r0 = r4;
L0834f194:
    r3 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000001u;
    if (!fC) goto L0834f1e0;
L0834f19e:
    r8 = r8 + 0x00000001u;
L0834f1a2:
    r3 = *(volatile uint32_t *)((_frame + 944));
    r5 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0834f12a;
L0834f1ac:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r11 = r6 & 0xFFu;
    r0 = r11;
    r5 = r5 + r3;
    r0 = ext_0836361c(r0, r1, r2, r3);
    r5 = r5 & 0xFFFFu;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834f130;
L0834f1c2:
    r3 = 0x101Cu;
    r1 = 0x060CC26Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L0834f12a;
L0834f1e0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r1 * r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)lr_;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = (uint32_t)(r12 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r12 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r12);
    r3 = r3 - r12 * r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r3;
    goto L0834f194;
L0834f210:
    r9 = 0x04026BB4u;
    r10 = 0x14245388u;
    r8 = 0x00000000u;
    goto L0834f1a2;
    return r0;
}
