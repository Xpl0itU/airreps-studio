/*
 * app_fn_08351690 -- S865 stock function at 0x08351690.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 26/26 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08351690__08351690.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834f740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08355830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083649f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364a60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364c58(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08351690(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08351690;
L08351690:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0xB0010000u;
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1536));
    r5 = r1;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = r0 & 0xFFFFu;
    r0 = ext_08355830(r0, r1, r2, r3);
    _res = (r5 & 0x0000020Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083516dc;
L083516ae:
    r5 = (r5 & 0x00000200u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083516c4;
L083516b4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = 0x14245CB0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 17)) = (uint8_t)r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
L083516c4:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r4 = sh_lsl(r3, 0x0000001Cu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083516d4;
L083516ce:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364a60(r0, r1, r2, r3);
L083516d4:
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L083516dc:
    _res = (r5 & 0x00000031u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083516d4;
L083516e2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r9 = 0x14245CB0u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0835e5e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = (r0 & ~0xF0000000u);
    r0 = (r0 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08364c58(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r3 = (r3 & 0x000000DAu);
    if (r3 == 0) goto L08351714;
L0835170a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
L08351714:
    r7 = 0xB0010000u;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1552));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 17)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 18)) = (uint8_t)r3;
    r0 = ext_0834f740(r0, r1, r2, r3);
    r11 = (r5 & 0x00000001u);
    _res = r11;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (r8 >> 9) & 0x00000001u;
    if (fZ) goto L08351746;
L0835173a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e5b8(r0, r1, r2, r3);
L08351746:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r2 = (r3 & 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083517a6;
L08351750:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1536));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351776;
L08351758:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083649f0(r0, r1, r2, r3);
L0835175e:
    { int64_t _d = (int64_t)(r10) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r8)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351786;
L08351762:
    r2 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1392));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1392)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r3;
    goto L083516d4;
L08351776:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1536));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835175e;
L0835177e:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364a60(r0, r1, r2, r3);
    goto L0835175e;
L08351786:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083517a0;
L0835178c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint8_t)r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L083517a0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r11;
    goto L083516d4;
L083517a6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r3 = (r3 & 0x000000D0u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083517ba;
L083517b0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083516d4;
L083517b6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r2;
    goto L083516d4;
L083517ba:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083516d4;
L083517c2:
    r1 = 0x142453B4u;
    { int64_t _d = (int64_t)(r10) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r8)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13)) = (uint8_t)r3;
    }
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 30));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 12)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 30)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r2;
    goto L083516d4;
    return r0;
}
