/*
 * boot_0800b84c — shared-body unit, flash span [0x0800b84c, 0x0800b8d4).
 * Task HO: the fragment family is converted as ONE unit at the whole
 * parent extent; every entry below was proven as an entry by
 * bootregion_probe.py (per-entry cases, coverage over the
 * union body). See decomp/cwork/RESULTS-HO.md.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b6bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800bb28(uint32_t, uint32_t, uint32_t, uint32_t);
static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }

__attribute__((section(".text.func_0800b84c"), used))
uint32_t boot_0800b84c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b84c;
L0800b84c:
    { int64_t _d = (int64_t)(r0) - (0x000000D0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000D0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if ((fC && !fZ)) goto L0800b866;
L0800b854:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b6bc(r0, r1, r2, r3);
L0800b85a:
    r2 = 0x04006F00u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b85e:
    { int64_t _d = (int64_t)(r3) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b88a;
L0800b862:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b8b2;
L0800b866:
    r3 = r0 - 0x000000D2u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800b87a;
L0800b86e:
    r3 = 0x04015000u;
    r3 = r3 + r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 894)) = (uint8_t)r2;
    goto L0800b85a;
L0800b87a:
    r1 = sh_lsl(r0, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800b8ae;
L0800b87e:
    r2 = 0xA2030000u;
    r3 = (r0 >> 0) & 0x000001FFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2896)) = (uint32_t)r3;
    goto L0800b85a;
L0800b88a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    { int64_t _d = (int64_t)(r1) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r4)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Eu;
    if (!fZ) goto L0800b8aa;
L0800b894:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L0800b862;
L0800b898:
    r2 = r3 & 0xFFu;
    r0 = r2;
    r0 = ext_0800a644(r0, r1, r2, r3);
    r1 = r0;
    r0 = r2;
    r0 = ext_0800bb28(r0, r1, r2, r3);
    goto L0800b862;
L0800b8aa:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b85e;
L0800b8ae:
    r0 = ~0x00000001u;
L0800b8b2:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

__attribute__((section(".text.func_0800b8c0"), used))
uint32_t boot_0800b8c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b8c0;
L0800b84c:
    { int64_t _d = (int64_t)(r0) - (0x000000D0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000D0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if ((fC && !fZ)) goto L0800b866;
L0800b854:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b6bc(r0, r1, r2, r3);
L0800b85a:
    r2 = 0x04006F00u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b85e:
    { int64_t _d = (int64_t)(r3) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b88a;
L0800b862:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b8b2;
L0800b866:
    r3 = r0 - 0x000000D2u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800b87a;
L0800b86e:
    r3 = 0x04015000u;
    r3 = r3 + r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 894)) = (uint8_t)r2;
    goto L0800b85a;
L0800b87a:
    r1 = sh_lsl(r0, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800b8ae;
L0800b87e:
    r2 = 0xA2030000u;
    r3 = (r0 >> 0) & 0x000001FFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2896)) = (uint32_t)r3;
    goto L0800b85a;
L0800b88a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    { int64_t _d = (int64_t)(r1) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r4)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Eu;
    if (!fZ) goto L0800b8aa;
L0800b894:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L0800b862;
L0800b898:
    r2 = r3 & 0xFFu;
    r0 = r2;
    r0 = ext_0800a644(r0, r1, r2, r3);
    r1 = r0;
    r0 = r2;
    r0 = ext_0800bb28(r0, r1, r2, r3);
    goto L0800b862;
L0800b8aa:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b85e;
L0800b8ae:
    r0 = ~0x00000001u;
L0800b8b2:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b8c0:
    r3 = 0xA2030B30u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = sh_lsl(r3, 0x00000009u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800b8ce;
L0800b8c8:
    r0 = 0x00000036u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b84c;
L0800b8ce:
    return r0;
    return r0;
}
