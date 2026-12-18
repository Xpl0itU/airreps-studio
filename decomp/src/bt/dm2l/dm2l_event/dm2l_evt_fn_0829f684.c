/*
 * dm2l_evt_fn_0829f684 -- S865 CM4, span 992.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 127 completed); gen 148
 * compared, gen2 96 compared, bespoke 16 compared
 * (verify_ej.py builders), zero failures, 61/61 basic
 * blocks covered on the original. FA's three closing
 * hand cases (walk-overflow log, chase-log arm,
 * scan-continue arm) closed the last 3 blocks over
 * the FA checkpoint figure of 58/61. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aee28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb69c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c2220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d07a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d09dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3550(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t dm2l_evt_fn_0829f684(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829f684;
L0829f684:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r9 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    r7 = r0;
    if (r0 != 0) goto L0829f6ac;
L0829f6a0:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x056Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829f6ac:
    r1 = r7 + 0x000002B0u;
    r0 = 0x00000049u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0829f6c8;
L0829f6ba:
    r0 = r9;
    r0 = ext_08309150(r0, r1, r2, r3);
L0829f6c0:
    r0 = r4;
L0829f6c2:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829f6c8:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fa60;
L0829f6d8:
    r3 = r9 + r5;
    r8 = r0;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    r8 += 12;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1)) = (uint8_t)r3;
    r4 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r5 = (r5 | r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f70c;
L0829f6fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    if (r3 == 0) goto L0829f70c;
L0829f702:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f760;
L0829f70c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x0605D41Fu;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r3 = 0x00000021u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8 + 0x00000003u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000061u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
L0829f734:
    r5 = 0x14245C9Au;
    r6 = 0x14245C9Bu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060C40BBu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r2 = r9;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L0829f6c0;
L0829f760:
    r10 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r10;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x14244B64u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
    r11 = r3 + 0x00000120u;
    { int64_t _d = (int64_t)(r6) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r11)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f86c;
L0829f77e:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
    r2 = 0x059Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829f78a:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    r3 = r3 + sh_lsl(r5, 2u);
    r10 = 0x14242F8Cu;
    r11 = 0x060C3FEDu;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r6 = 0x00000006u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829f79c:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (r6 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f8e4;
L0829f7a6:
    r3 = *(volatile uint32_t *)((_frame + 944));
    r6 = 0x0832EE9Au;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308));
    r10 = 0x0832E881u;
L0829f7b2:
    r2 = 0x14244C94u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f926;
L0829f7ba:
    r2 = *(volatile uint32_t *)((_frame + 944));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 300));
    r6 = r3 - 0x00000008u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r6)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r5;
    if (!fZ) goto L0829f9bc;
L0829f7d2:
    r1 = 0x0605A51Bu;
    r2 = r5;
    r0 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r10 = r5;
L0829f7de:
    r3 = r5;
    r1 = 0x0605A4D4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829f7ec:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829fa1e;
L0829f7f2:
    r2 = *(volatile uint32_t *)((_frame + 940));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 112)) = (uint16_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 126)) = (uint16_t)r5;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r0 = ext_082d09dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r1 = 0x14242F14u;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 680));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 680)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r2;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14242E44u;
    r0 = 0x14242F14u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 684));
    if (r3 == 0) goto L0829f84e;
L0829f83e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    if (r2 == 0) goto L0829f84e;
L0829f842:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 684)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 684)) = (uint32_t)r5;
L0829f84e:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8 + 0x00000003u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9)) = (uint8_t)r4;
    r0 = r4;
    r0 = ext_081fd28a(r0, r1, r2, r3);
    goto L0829f734;
L0829f86c:
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
L0829f870:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r3 == 0) goto L0829f89e;
L0829f874:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f89e;
L0829f87c:
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f89e;
L0829f880:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    r3 = r3 + sh_lsl(r5, 2u);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -20)) = (uint32_t)r2;
    if ((!fC || fZ)) goto L0829f89e;
L0829f892:
    r2 = 0x05A9u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r1 = 0x0832EE9Au;
    r0 = 0x0832E881u;
L0829f89e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r6) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r11)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f870;
L0829f8a4:
    r11 = 0x060C3FB0u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829f8aa:
    r3 = r6 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829f78a;
L0829f8b2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r6 << 2)));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r1 = r3 + 0x000002E8u;
    r0 = r3 + 0x000002B0u;
    r0 = ext_082d3550(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = r3;
    r0 = ext_082bb69c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = r3;
    r0 = ext_082d07a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L0829f8aa;
L0829f8e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    if (r3 == 0) goto L0829f920;
L0829f8ea:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f920;
L0829f8f4:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f920;
L0829f8f8:
    r1 = r5 + 0x000002E8u;
    r0 = r5 + 0x000002B0u;
    r0 = ext_082d3550(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082bb69c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082d07a0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -20));
    r1 = r11;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829f920:
    r10 = r10 + 0x00000008u;
    goto L0829f79c;
L0829f926:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829f944;
L0829f934:
    r2 = 0x05D4u;
    r1 = r6;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
L0829f944:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 54));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f974;
L0829f94c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = 0x060C4033u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082abd62(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r0 = r5;
    r0 = ext_082c2220(r0, r1, r2, r3);
L0829f974:
    r3 = r11;
    goto L0829f7b2;
L0829f9bc:
    r1 = 0x060C4078u;
    r11 = r5;
L0829f9c0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 << (0x00000002u & 0xFFu);
    if (!fZ) goto L0829fa14;
L0829f9cc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fa14;
L0829f9d8:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 110));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fa14;
L0829f9e0:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 112));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fa14;
L0829f9e8:
    r12 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    r2 = r2 + r12;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -32)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x060C4078u;
L0829fa02:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFu;
    if (fZ) goto L0829f7de;
L0829fa10:
    r10 = r3;
    goto L0829f9c0;
L0829fa14:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000038u;
    r2 = r2 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -32)) = (uint32_t)r11;
    goto L0829fa02;
L0829fa1e:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2)));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829fa5c;
L0829fa2a:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829fa5c;
L0829fa32:
    r0 = r6;
    r0 = ext_082d0b20(r0, r1, r2, r3);
    if (r0 == 0) goto L0829fa5c;
L0829fa3a:
    r1 = r11 + 0x0000020Cu;
    r0 = r11 + 0x000001D4u;
    r0 = ext_082d3550(r0, r1, r2, r3);
    r0 = r11;
    r0 = ext_082aee28(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    r1 = 0x0605A85Au;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829fa5c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829f7ec;
L0829fa60:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829f6c2;
    return r0;
}
