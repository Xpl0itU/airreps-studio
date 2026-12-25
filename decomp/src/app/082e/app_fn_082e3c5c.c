/*
 * app_fn_082e3c5c -- S865 stock function at 0x082E3C5C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e3c5c__082e3c5c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e3028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309110(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309540(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098b0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e3c5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e3c5c;
L082e3c5c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04026C30u;
    r8 = r8 + r0;
    r6 = 0x0000024Cu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -2));
    { int64_t _d = (int64_t)(r5) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    r6 = r5 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4 + r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2948));
    r7 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e3d2a;
L082e3c86:
    r0 = ext_082d5294(r0, r1, r2, r3);
    r3 = sh_lsl(r0, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082e3d62;
L082e3c8e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e3d62;
L082e3c96:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3272)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3273)) = (uint8_t)r3;
    r0 = r6 + 0x00000B84u;
    r0 = r0 + r4;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_08309780(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3272));
    r0 = *(volatile uint32_t *)((_frame + 980));
    r3 = r3 + 0x0000056Au;
    r3 = r4 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L082e3cc8;
L082e3cc4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 3504)) = (uint32_t)r3;
L082e3cc8:
    r9 = 0x0000024Cu;
    r9 = r9 * r5 + r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3273));
    r3 = r3 + 0x0000056Eu;
    r3 = r4 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 3508)) = (uint32_t)r3;
    r0 = ext_082e3028(r0, r1, r2, r3);
    r0 = r6 + 0x00000D90u;
    r0 = r0 + r4;
    r0 = ext_081fd2b0(r0, r1, r2, r3);
    r1 = r6 + 0x00000C04u;
    r10 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = 0x00030D40u;
    r1 = r1 + r4;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 3164));
    r2 = r6 + 0x00000C44u;
    { uint64_t _s = (uint64_t)(r1) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r2 = r2 + r4;
    r0 = ext_083092a0(r0, r1, r2, r3);
    r3 = 0x1424609Cu;
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r0 = ext_08309110(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 984));
    r0 = 0x060D1F71u;
    r2 = r10;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309540(r0, r1, r2, r3);
L082e3d2a:
    r3 = 0x0000024Cu;
    r4 = r3 * r5 + r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x060D1FCAu;
    r3 = r3 + r7;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2965));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3272));
    r2 = r2 & 0xFFu;
    r0 = ext_08309540(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    if (r3 != 0) goto L082e3d76;
L082e3d56:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
L082e3d5c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e3d62:
    r3 = 0x0000024Cu;
    r3 = r3 * r5 + r4;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3272)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3273)) = (uint8_t)r2;
    goto L082e3d2a;
L082e3d76:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_083098b0(r0, r1, r2, r3);
    goto L082e3d5c;
    return r0;
}
