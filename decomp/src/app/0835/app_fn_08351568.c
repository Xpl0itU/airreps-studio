/*
 * app_fn_08351568 -- S865 stock function at 0x08351568.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 22/22 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08351568__08351568.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834f740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08355830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08351568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08351568;
L08351568:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0xB0010000u;
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1536));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFFFu;
    r0 = ext_08355830(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1536));
    r3 = (r3 & 0x0000020Cu);
    if (r3 == 0) goto L083515aa;
L08351588:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1536));
    r4 = sh_lsl(r3, 0x0000001Cu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083515a2;
L0835159c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364a60(r0, r1, r2, r3);
L083515a2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_0835ec28(r0, r1, r2, r3);
L083515aa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1536));
    r3 = (r3 & 0x00000031u);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083515a2;
L083515b6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0835e5e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = (r0 & ~0xF0000000u);
    r0 = (r0 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08364c58(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1544));
    r3 = (r3 & 0x000000DAu);
    if (r3 == 0) goto L083515e4;
L083515da:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = 0x14245CB0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
L083515e4:
    r7 = 0xB0010000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1552));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0834f740(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r2 = (r3 & 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 >> 9) & 0x00000001u;
    if (fZ) goto L08351656;
L08351602:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1536));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351620;
L0835160a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083649f0(r0, r1, r2, r3);
L08351610:
    { int64_t _d = (int64_t)(r8) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r6)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08351630;
L08351614:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08351620:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1536));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08351610;
L08351628:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364a60(r0, r1, r2, r3);
    goto L08351610;
L08351630:
    r2 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1536));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835164e;
L0835163c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835164e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1536));
    goto L083515a2;
L08351656:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r3 = (r3 & 0x000000D0u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08351668;
L08351660:
    { int64_t _d = (int64_t)(r8) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r6)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083515a2;
L08351664:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r2;
    goto L083515a2;
L08351668:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1544));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083515a2;
L08351670:
    r2 = 0x142453B4u;
    { int64_t _d = (int64_t)(r8) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r6)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    }
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 30));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 30)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
    goto L083515a2;
    return r0;
}
