/*
 * app_fn_082a04d8 -- S865 stock function at 0x082A04D8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 18/18 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082a04d8__082a04d8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082a0414(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cd8e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d42b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4340(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082a04d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a04d8;
L082a04d8:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = r8;
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    r7 = r7 + r5;
    if (r0 != 0) goto L082a0500;
L082a04f4:
    r1 = 0x0832EEF1u;
    r0 = 0x0832E881u;
    r2 = 0x0206u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082a0500:
    r6 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a0514;
L082a0508:
    r1 = 0x0832EEF1u;
    r0 = 0x0832E881u;
    r2 = 0x0207u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082a0514:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0605A2D2u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x142465FDu;
    r9 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r9;
    r3 = 0x14245373u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r9;
    r3 = 0x142465CCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 912));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082a0574;
L082a053c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDD2u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L082a0574;
L082a054a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 912));
    r1 = 0x060C448Fu;
    r3 = (r3 & ~0x00000008u);
    r0 = r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 912)) = (uint8_t)r3;
    r2 = r9;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082cd8e0(r0, r1, r2, r3);
L082a0574:
    r1 = r4 + 0x000002B0u;
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    if (r0 == 0) goto L082a0588;
L082a0580:
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082cd8e0(r0, r1, r2, r3);
L082a0588:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    if (r3 != 0) goto L082a05b6;
L082a058c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 129)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    if (r3 == 0) goto L082a05a4;
L082a0596:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    if (r3 == 0) goto L082a05a4;
L082a059a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    r0 = r4;
    r0 = ext_082d4340(r0, r1, r2, r3);
L082a05a4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    r0 = r4;
    r0 = ext_082d42b0(r0, r1, r2, r3);
    if (r0 == 0) goto L082a05c2;
L082a05b0:
    r0 = r4;
    r0 = ext_082a0414(r0, r1, r2, r3);
L082a05b6:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a05be:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a05c2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a05be;
    return r0;
}
