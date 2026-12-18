/*
 * app_fn_0820087c -- S865 CM4, span 1188.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 42 compared
 * (HAND 24 in verify_ej.py), zero failures, 81/81
 * basic blocks covered on the original.
 * A message handler keyed on entry r0's class byte.
 * The 0x10xxxxxx body requires the 0x14231f4c /
 * 0x14231f50 cells (poked) and cascades on the full
 * id (0x10000109 flag arm, the 0x10000101 deep arm
 * split on the signed [r5+4] halfword and the handle
 * type byte at +0x12, 0x1000010e / 0x10000117 tail,
 * 0x1000011f pair); the 0x28xxxxxx body covers the
 * 0x28000000 handle check and the 0x28000001
 * two-round exchange, whose frame struct is filled
 * by modelling 0x08285194 with a register-relative
 * write. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fea20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fee80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fff24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082006a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f94c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082773ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082840ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082853de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0820087c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820087c;
L0820087c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 & 0xFF000000u);
    { int64_t _d = (int64_t)(r3) - (0x10000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x10000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r6 = r1;
    r5 = r2;
    if (fZ) goto L082008a2;
L08200892:
    { int64_t _d = (int64_t)(r3) - (0x28000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x28000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200bfc;
L0820089a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082008a2:
    r3 = r0;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r0 = 0x08338C50u;
    r1 = 0x06060B56u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082008be;
L082008b6:
    r2 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r8 = r2;
    if (r3 != 0) goto L082008ca;
L082008be:
    r1 = 0x06060B98u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082008c2:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820089a;
L082008ca:
    r2 = 0x1000010Fu;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082008f8;
L082008d0:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200b6a;
L082008d8:
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200912;
L082008de:
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082008e4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = sh_lsl(r2, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0820089a;
L082008ea:
    r2 = (r2 & ~0x00000002u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r0 = ext_082773ec(r0, r1, r2, r3);
    goto L0820089a;
L082008f8:
    r3 = 0x10000117u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200b6a;
L08200900:
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200906:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200bd8;
L0820090c:
    r1 = 0x06060E04u;
    r2 = r5;
    goto L082008c2;
L08200912:
    if (r5 != 0) goto L0820091a;
L08200914:
    r1 = 0x06060BD9u;
    r2 = r5;
    goto L082008c2;
L0820091a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06060C0Bu;
    *(volatile uint32_t *)((_frame + 956)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r3 = r4;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x14231F45u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08200952;
L0820094c:
    r0 = 0x88040005u;
    r0 = ext_082011a4(r0, r1, r2, r3);
L08200952:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + 4)));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08200a9e;
L0820095e:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082009f2;
L08200962:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200966:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r2 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200982;
L08200970:
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L0820097c:
    r1 = 0x06060C75u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082008c2;
L08200982:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820089a;
L08200986:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08275ff8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x0000002Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000002Au)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082009b8;
L08200992:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000007D0u;
L082009b0:
    r0 = 0x88040004u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L0820089a;
L082009b8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00008000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082009c2:
    { int64_t _d = (int64_t)(r6) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000013u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082009c8:
    r1 = 0x06060CB0u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r1 = 0x00000258u;
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082009b0;
L082009f2:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r6;
    if (r4 == 0) goto L08200a12;
L082009fa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a5c;
L08200a00:
    r1 = 0x06060D0Du;
    r0 = 0x08338C50u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L08200a0a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0827601c(r0, r1, r2, r3);
    goto L0820089a;
L08200a12:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08200a5c;
L08200a1e:
    r0 = ext_081feca4(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200a0a;
L08200a28:
    r1 = 0x06060D54u;
    r0 = 0x08338C50u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a40;
L08200a38:
    r0 = r6 + 0x0000000Cu;
    r0 = ext_08275060(r0, r1, r2, r3);
L08200a40:
    r1 = r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
L08200a56:
    r0 = ext_082006a4(r0, r1, r2, r3);
    goto L0820089a;
L08200a5c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a98;
L08200a62:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x14231F54u;
    r3 = (r3 & ~0x00000004u);
    r1 = r4 + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r0 = 0x88040004u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x081FFAADu;
    r0 = 0x88040004u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000FA0u;
    r0 = ext_082011d4(r0, r1, r2, r3);
L08200a98:
    r1 = r5;
    r0 = r4;
    goto L08200a56;
L08200a9e:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200ab6;
L08200aa2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    goto L0820089a;
L08200ab6:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b62;
L08200aba:
    { int64_t _d = (int64_t)(r6) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Bu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200afa;
L08200abe:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200ac4:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x14231F54u;
    r3 = (r3 | 0x00000006u);
    r1 = r4 + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r0 = 0x88040004u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000FA0u;
    goto L082009b0;
L08200afa:
    { int64_t _d = (int64_t)(r6) - (0x000000B0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000B0u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b1e;
L08200afe:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200abe;
L08200b0e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200abe;
L08200b12:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b1e;
L08200b16:
    r0 = ext_081fea20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200abe;
L08200b1e:
    r7 = 0x14232024u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 & ~0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L08200b4a;
L08200b32:
    r2 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x06060D9Eu;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x08202D39u;
    r0 = 0x8804000Bu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082011d4(r0, r1, r2, r3);
L08200b4a:
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200b58:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    goto L0820089a;
L08200b62:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08200390(r0, r1, r2, r3);
    goto L0820089a;
L08200b6a:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_081fee80(r0, r1, r2, r3);
    goto L0820089a;
L08200bd8:
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08200bea;
L08200be4:
    r1 = 0x06060E3Bu;
    r2 = r0;
    goto L082008c2;
L08200bea:
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200bf6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    goto L0820089a;
L08200bfc:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r3 = r0;
    r1 = 0x06060E75u;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x28000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x28000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200cbe;
L08200c10:
    r3 = 0x28000001u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200c18:
    r2 = 0x0830A5F4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r2 = 0x0201u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 972)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 970));
    if (r3 == 0) goto L08200c6a;
L08200c5c:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
L08200c6a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x0202u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 970));
    if (r3 == 0) goto L08200ca4;
L08200c96:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
L08200ca4:
    r3 = *(volatile uint16_t *)((_frame + 980));
    r1 = 0x06060F00u;
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 982));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    goto L08200cea;
L08200cbe:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200cc4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200cd2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0 + 0x0000000Cu;
    if (r3 != 0) goto L08200cf0;
L08200cda:
    r3 = 0x0830A5F4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r4;
L08200cea:
    r0 = ext_0821f94c(r0, r1, r2, r3);
    goto L0820089a;
L08200cf0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082853de(r0, r1, r2, r3);
    r3 = 0x0830FB08u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r0;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_082840ec(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_082840ec(r0, r1, r2, r3);
    r1 = 0x06060EB7u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820089a;
    return r0;
}
