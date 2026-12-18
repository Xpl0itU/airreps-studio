/*
 * lc_fn_082e0348 -- S865 CM4, span 1796.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (127 seeded cases, 127 completed);
 * gen 148 compared, gen2 96 compared, bespoke 12
 * compared (HAND 13 in verify_ej.py), zero
 * failures, 56/56 basic blocks covered on the
 * original. Record handler: the record sits at
 * arg0 + [arg0]h in scratch, type byte at
 * record+1 (0x40 / 0x41 / 0x87), counts at +2/+3;
 * the global struct at 0x04025b98 is demand-paged
 * (its +0x2ec / +0x2f0 / +0x30e fields poked per
 * case); object callees are modelled to scratch
 * buffers with formed pointer fields. The B loop
 * is only reached through a completed A loop;
 * the 0x082e06cc wrap arm is seeded by the
 * [sp+0x28]h halfword ext_08309a80 leaves (its
 * output pointer is r1); the 0x082e0910 beq
 * tests the 0x082e0904 tst on (r8 - [obj+0x38]),
 * so ext_0830a0e0 returns a bit-27 value for the
 * commit arm. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dc3be(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dc472(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dc5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083099b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082e0348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e0348;
L082e0348:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e0812;
L082e035c:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e097e;
L082e0362:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e0a48;
L082e0368:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    if (r3 != 0) goto L082e037c;
L082e036c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    if (r3 == 0) goto L082e037c;
L082e0370:
    r1 = 0x08331515u;
    r0 = 0x0832E881u;
    r2 = 0x128Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e037c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    if (r3 == 0) goto L082e03d0;
L082e0380:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e0390;
L082e0384:
    r1 = 0x08331515u;
    r0 = 0x0832E881u;
    r2 = 0x1294u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e0390:
    r5 = 0x04025B98u;
    r10 = 0x060D12D9u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08309a80(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 796)) = (uint8_t)r3;
    r9 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r5;
L082e03ae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r8 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e03fa;
L082e03b8:
    r8 = 0x08331515u;
    r9 = 0x0832E881u;
    r11 = 0x00000000u;
L082e03c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r10 = r11 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e0700;
L082e03d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r1 = 0x060D13B2u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e03e2:
    r0 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_08309200(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = 0x060D1417u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e03fa:
    r7 = 0x000000A2u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 * r8;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_08309180(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 91));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 242)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 92));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 258)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 93));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 259)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 94));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 260)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 95));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 261)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 96));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 262)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 97));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 263)) = (uint8_t)r3;
    r1 = r7 + 0x00000062u;
    r5 = r0;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r0 + 0x00000108u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 110));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 276)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 112));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 278)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x00000007u) | ((r1 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r2 = (r2 & ~0x0000000Fu) | ((r1 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x0000000Fu) | ((r1 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 114));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 118));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 188)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 120));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint16_t)r3;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 122));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 192)) = (uint16_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 + 0x0000000Eu;
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r2;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r2;
    r1 = r1 + r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 + 0x00000014u;
    r1 = r1 + r4;
    r0 = r11 + r2;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7 + 0x0000001Au;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r11 + 0x00000014u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7 + 0x0000002Au;
    r1 = r1 + r4;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 952));
    if (r0 == 0) goto L082e0524;
L082e050e:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11 + 0x00000026u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 37));
    r2 = (r2 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 37)) = (uint8_t)r2;
L082e0524:
    r6 = 0x000000A2u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r8 + r4;
    r1 = r7 + 0x00000053u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 76)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 72)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 80)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 92)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 96)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 82));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 36)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 76));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 52)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 77));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 81));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 60)) = (uint8_t)r2;
    r1 = r1 + r4;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11 + 0x0000000Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 52));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 60));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 124));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 125));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 101)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 128));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r3;
    r1 = r7 + 0x00000084u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r5 + 0x0000006Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7 + 0x00000090u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r5 + 0x00000150u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 154));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 420)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 156));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 422)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 150));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 88)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 200)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 165));
    if (r3 == 0) goto L082e061e;
L082e05fc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 412)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 160));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 160));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
L082e061e:
    r3 = 0x000000A2u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r8 + r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 160));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 416)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 159));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 415)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 161));
    r0 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 408)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e06a4;
L082e0646:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint16_t *)((_frame + 968));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = 0x14245CA0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 60));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 = 0x14245C9Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r1 = 0x060D132Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e0670:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r8 = r3 + sh_lsl(r8, 2u);
    r9 = r9 + 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 748)) = (uint32_t)r5;
    goto L082e03ae;
L082e06a4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r3 = r3 + r0;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 72));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 72)) = (uint16_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    r3 = 0x09C3u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e06e4;
L082e06cc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    r3 = r3 - 0x000009C4u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72)) = (uint16_t)r3;
L082e06e4:
    r3 = 0x14242DCCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = r3 + sh_lsl(r8, 2u);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 180)) = (uint16_t)r2;
    goto L082e0670;
L082e0700:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e0710;
L082e0704:
    r2 = 0x12EEu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e0710:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r7 = 0x0000002Fu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 748));
    r3 = r7 * r10;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    if (r0 != 0) goto L082e073a;
L082e0720:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 752));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e07f8;
L082e072a:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e072c:
    r2 = 0x12FAu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082e075e;
L082e073a:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r1 = r3 + 0x00000171u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r0 + 0x00000150u;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e0720;
L082e0750:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { uint64_t _s = (uint64_t)(r0) + (0x000000B8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000B8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r3 + sh_lsl(r0, 2u);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e072c;
L082e075e:
    r0 = r6;
    r0 = ext_08309a90(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_08309ba0(r0, r1, r2, r3);
    r7 = r0;
    if (r5 != 0) goto L082e077a;
L082e076e:
    r2 = 0x12FDu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e077a:
    if (r7 != 0) goto L082e0788;
L082e077c:
    r2 = 0x12FEu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e0788:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r1 = r3 + 0x00000148u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r2;
    r3 = 0x0000002Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    r10 = r3 * r10 + r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 361));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 367));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 360));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 368));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 57)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 365));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 366));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    r1 = 0x04026BA6u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22)) = (uint16_t)r3;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 152)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 26)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060D1370u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r11 = r11 + 0x00000001u;
    goto L082e03c4;
L082e07f8:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r1 = r3 + 0x00000171u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r4;
    r0 = r0 + 0x00000150u;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e072a;
L082e080e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e0750;
L082e0812:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e03e2;
L082e081a:
    r3 = 0x04025B98u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 556));
    if ((!fC || fZ)) goto L082e0832;
L082e0826:
    r1 = 0x08331515u;
    r0 = 0x0832E881u;
    r2 = 0x1328u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e0832:
    r2 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r10 = 0x06056B08u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 797)) = (uint8_t)r3;
    r9 = 0x00000000u;
L082e0842:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r7 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e0850;
L082e084c:
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e03e2;
L082e0850:
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083099b0(r0, r1, r2, r3);
    r6 = 0x000000B3u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r7 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r1;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r1 = (r1 & ~0x00000001u) | ((r12 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r1;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r1 = (r1 & ~0x00000001u) | ((r12 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r1;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r1 = (r1 & ~0x00000001u) | ((r12 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r3 = r6 + 0x00000008u;
    r8 = r4 + r3;
    r5 = r0;
    r1 = r8;
    r0 = ext_082dc3be(r0, r1, r2, r3);
    r1 = r6 + 0x0000007Au;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = r1 + r4;
    r0 = ext_082dc472(r0, r1, r2, r3);
    r1 = r8;
    r0 = r5;
    r0 = ext_082dc5e8(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 108)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r2;
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r8 = (r0 & ~0xF0000000u);
    r8 = (r8 & ~0x00000003u);
L082e08d4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 128));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r1 = r10;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 128));
    r2 = r1 + sh_lsl(r2, 2u);
    r2 = (r2 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r1 = r8 - r1;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r2;
    _res = (r1 & 0x08000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r2 = r2 + r1;
    r2 = r2 & 0xFFu;
    if (fZ) goto L082e0974;
L082e0912:
    { int64_t _d = (int64_t)(r2) - (0x00000024u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000024u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 - 0x00000025u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 128));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r3 = r8;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 138));
    { int64_t _d = (int64_t)(r2) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = 0x2710u;
    r1 = r5 + 0x00000038u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r2;
    r0 = r6 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 + 0x00000070u;
    r0 = ext_08309500(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 328)) = (uint32_t)r8;
    r0 = ext_083098f0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 332)) = (uint16_t)r0;
    r0 = ext_083098f0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 108)) = (uint16_t)r0;
    r7 = r3 + sh_lsl(r7, 2u);
    r9 = r9 + 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 756)) = (uint32_t)r5;
    goto L082e0842;
L082e0974:
    { int64_t _d = (int64_t)(r2) - (0x00000024u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000024u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 - 0x00000025u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r2;
    goto L082e08d4;
L082e097e:
    r3 = 0x04025B98u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 782));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3;
    if (!fZ) goto L082e09b0;
L082e098a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 782)) = (uint8_t)r2;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e03e2;
L082e09b0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r3 + 0x00000305u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x04297350u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 748));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 416));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = (r0 & ~0x000000F0u) | ((r6 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 416));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965));
    r0 = (r0 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965));
    r1 = (r1 & ~0x00000007u) | ((r0 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966));
    r1 = (r1 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967));
    r1 = (r1 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 968)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 970)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 971)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 972)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 796));
    if (r3 == 0) goto L082e0a42;
L082e0a32:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 744)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 745)) = (uint8_t)r3;
    }
L082e0a42:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772)) = (uint8_t)r3;
L082e0a48:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e03e2;
    return r0;
}
