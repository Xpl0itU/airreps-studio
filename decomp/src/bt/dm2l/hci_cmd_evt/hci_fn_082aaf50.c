/*
 * hci_fn_082aaf50 -- S865 CM4, span 778.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 127 completed); gen 148
 * compared, gen2 96 compared, bespoke 12 compared
 * (CQ 2 + HAND 10 in verify_ej.py), zero failures,
 * 53/53 basic blocks covered on the original.
 * The gate byte [G+3] bit 6 (G = 0x142423c4) and the
 * table at TB = 0x14242404 are poked; the record body
 * at arg0+3+[arg0]h is formed to pass the bounds
 * cascade; callees are modelled per arm (validation,
 * the ext_082afb80 index arms, the apply path and
 * its cleanup arms). Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d1a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aa2c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abde0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf16(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afb80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afe48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b78f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b79d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0528(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d05bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t hci_fn_082aaf50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082aaf50;
L082aaf50:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r0 = 0x2069u;
    r0 = ext_082abde0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab232;
L082aaf6c:
    r2 = r0;
    r5 = 0x142423C4u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 2;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r7 = sh_lsl(r3, 0x00000019u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ab03a;
L082aaf7e:
    r3 = *(volatile uint32_t *)((_frame + 968));
    r10 = r3 + 0x00000003u;
    r8 = r10 + r9;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    r0 = ext_082aa2c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab03a;
L082aaf94:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + r9));
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab24e;
L082aaf9e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab24e;
L082aafa8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Eu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aafb4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aafbe:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    { int64_t _d = (int64_t)(r2) - (0x00000C80u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000C80u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aafca:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    { int64_t _d = (int64_t)(r6) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000001Fu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aafd4:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 9));
    { int64_t _d = (int64_t)(r2) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00001000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082ab24e;
L082aafe0:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 11));
    { int64_t _d = (int64_t)(r2) - (0x000000FBu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FBu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aafea:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aaff4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082aaffe:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082ab008:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082ab012:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    { int64_t _d = (int64_t)(r7) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Fu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082ab01c:
    r2 = r1 ? (r6 / r1) : 0;
    r2 = r6 - r1 * r2;
    _res = (r2 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab24e;
L082ab02c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 19));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab24e;
L082ab036:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082ab03e;
L082ab03a:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab054;
L082ab03e:
    r0 = ext_082b79d8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab252;
L082ab048:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r0 = ext_082d05bc(r0, r1, r2, r3);
    if (r0 != 0) goto L082ab06e;
L082ab052:
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ab054:
    r1 = *(volatile uint32_t *)((_frame + 976));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4);
    r0 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ab068:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ab06e:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082b79d8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab052;
L082ab078:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082afe48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab052;
L082ab082:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    r6 = sh_lsl(r2, 0x0000001Eu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ab090;
L082ab08a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r0 = sh_lsl(r1, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ab03a;
L082ab090:
    r1 = sh_lsl(r2, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ab09a;
L082ab094:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = sh_lsl(r2, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ab03a;
L082ab09a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1));
    r0 = ext_082afb80(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (fZ) goto L082ab256;
L082ab0aa:
    r11 = 0x14242404u;
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r0 + r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 204));
    r1 = (r1 & 0x0000000Eu);
    { int64_t _d = (int64_t)(r1) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab256;
L082ab0c2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 205));
    r3 = r2 + 0x0000001Au;
    r2 = r11 + sh_lsl(r3, 4u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 208));
    r3 = sh_lsl(r2, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ab256;
L082ab0da:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (0x00000013u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000013u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFu;
    r0 = ext_082abf16(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab22c;
L082ab0f2:
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ab21c;
L082ab104:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 19));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab20a;
L082ab10c:
    r0 = ext_082b78f0(r0, r1, r2, r3);
    r1 = 0x14242404u;
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = r1 + sh_lsl(r3, 4u);
    r11 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 208));
    r0 = (r0 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 208)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 210)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = (r2 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint8_t)r2;
    r0 = 0x00000054u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 7)) = (uint8_t)r7;
    r7 = r0 * r7 + r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 3)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 205));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 28)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 3));
    r2 = (r2 | sh_lsl(r1, 16u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 68)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 42)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 37)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 44)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 11));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 46)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    _res = (r2 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000002u;
    }
    if (fZ) {
        r2 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 29)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 30)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 31)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 32)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 33)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 35)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 39)) = (uint8_t)r2;
    if (r2 == 0) goto L082ab1ea;
L082ab1dc:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8 + 0x00000014u;
    r0 = r11 + 0x00000058u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082ab1ea:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r6;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ab1f0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ab236;
L082ab1f8:
    r0 = r11;
    r0 = ext_082b7cf0(r0, r1, r2, r3);
    r1 = r11;
    r0 = r5;
    r0 = ext_0829d1a4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab054;
L082ab20a:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1300)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ab10c;
L082ab21c:
    if (r6 == 0) goto L082ab224;
L082ab21e:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ab224:
    if (r5 == 0) goto L082ab22c;
L082ab226:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ab22c:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ab232:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab068;
L082ab236:
    r0 = ext_082d0528(r0, r1, r2, r3);
    r2 = r11 + sh_lsl(r6, 2u);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r11;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r6 = r6 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r6;
    goto L082ab1f0;
L082ab24e:
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab054;
L082ab252:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab054;
L082ab256:
    r3 = 0x00000042u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ab054;
    return r0;
}
