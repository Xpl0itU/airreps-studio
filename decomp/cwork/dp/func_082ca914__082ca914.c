/*
 * func_082ca914 — S865 CM4 image, flash 0x082CA914, 364 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082ca914  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082ca918  mov r5, r0
 *   0x082ca91a  ldr r6, [pc, #0x164]
 *   0x082ca91c  ldrb r3, [r0]
 *   0x082ca91e  ldr r1, [pc, #0x164]
 *   0x082ca920  ldr r4, [r6]
 *   0x082ca922  movs r2, #1
 *   0x082ca924  movs r0, #0
 *   0x082ca926  bl #0x81fd344
 *   0x082ca92a  ldrb r3, [r5]
 *   0x082ca92c  add.w r8, r4, #0x2e8
 *   0x082ca930  cmp r3, #6
 *   0x082ca932  bhi.w #0x82caa6e
 *   0x082ca936  tbb [pc, r3]
 *   0x082ca942  movs r2, #0xa
 *   0x082ca944  mov r1, r5
 *   0x082ca946  mov r0, r8
 *   0x082ca948  bl #0x82d32dc
 *   0x082ca94c  movs r3, #1
 *   0x082ca94e  strb r3, [r5]
 *   0x082ca950  movs r0, #1
 *   0x082ca952  b #0x82ca9b2
 *   0x082ca954  ldrb r3, [r4, #5]
 *   0x082ca956  cmp r3, #1
 *   0x082ca958  bne #0x82ca97c
 *   0x082ca95a  ldrh.w r3, [r4, #0xb4]
 *   0x082ca95e  strh.w r3, [r4, #0x24c]
 *   0x082ca962  ldrb r3, [r4, #5]
 *   0x082ca964  clz r3, r3
 *   0x082ca968  lsrs r3, r3, #5
 *   0x082ca96a  str r3, [sp]
 *   0x082ca96c  movs r2, #1
 *   0x082ca96e  movs r3, #0x3e
 *   0x082ca970  mov r1, r5
 *   0x082ca972  mov r0, r8
 *   0x082ca974  bl #0x82d31c8
 *   0x082ca978  movs r3, #2
 *   0x082ca97a  b #0x82ca94e
 *   0x082ca97c  ldrb.w r3, [r4, #0x74]
 *   0x082ca980  cmp r3, #1
 *   0x082ca982  bne #0x82ca962
 *   0x082ca984  ldr r0, [r6]
 *   0x082ca986  bl #0x82bb96c
 *   0x082ca98a  b #0x82ca962
 *   0x082ca98c  ldr r0, [r6]
 *   0x082ca98e  ldrb.w r7, [r4, #0x24f]
 *   0x082ca992  add.w r0, r0, #0x324
 *   0x082ca996  movs r2, #9
 *   0x082ca998  movs r1, #2
 *   0x082ca99a  cbnz r7, #0x82ca9b8
 *   0x082ca99c  bl #0x82cc2b8
 *   0x082ca9a0  mov r3, r7
 *   0x082ca9a2  mov r0, r5
 *   0x082ca9a4  movs r2, #2
 *   0x082ca9a6  movs r1, #0xd
 *   0x082ca9a8  bl #0x82d3134
 *   0x082ca9ac  movs r3, #3
 *   0x082ca9ae  strb r3, [r5]
 *   0x082ca9b0  mov r0, r3
 *   0x082ca9b2  add sp, #8
 *   0x082ca9b4  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082ca9b8  bl #0x82cc2b8
 *   0x082ca9bc  ldrb.w r3, [r4, #0x39]
 *   0x082ca9c0  lsls r0, r3, #0x1c
 *   0x082ca9c2  bmi #0x82ca9c8
 *   0x082ca9c4  movs r0, #0
 *   0x082ca9c6  b #0x82ca9b2
 *   0x082ca9c8  ldr r3, [pc, #0xbc]
 *   0x082ca9ca  ldrb r3, [r3, #5]
 *   0x082ca9cc  lsls r1, r3, #0x1c
 *   0x082ca9ce  bpl #0x82ca9c4
 *   0x082ca9d0  ldrb r3, [r4, #5]
 *   0x082ca9d2  cmp r3, #0
 *   0x082ca9d4  bne #0x82ca9c4
 *   0x082ca9d6  ldrb.w r3, [r4, #0x250]
 *   0x082ca9da  cmp r3, #2
 *   0x082ca9dc  bne #0x82ca9c4
 *   0x082ca9de  ldrb.w r4, [r4, #0x74]
 *   0x082ca9e2  cmp r4, #0
 *   0x082ca9e4  bne #0x82ca9c4
 *   0x082ca9e6  ldr r0, [r6]
 *   0x082ca9e8  bl #0x82bb960
 *   0x082ca9ec  b #0x82ca9c4
 *   0x082ca9ee  movs r1, #0x12
 *   0x082ca9f0  movs r0, #8
 *   0x082ca9f2  bl #0x82abd14
 *   0x082ca9f6  mov r7, r0
 *   0x082ca9f8  cmp r0, #0
 *   0x082ca9fa  beq #0x82caa7c
 *   0x082ca9fc  ldrh r0, [r0]
 *   0x082ca9fe  ldrb.w r3, [r4, #0x24f]
 *   0x082caa02  add r0, r7
 *   0x082caa04  movs r2, #6
 *   0x082caa06  strb r3, [r0, #2]
 *   0x082caa08  ldrb r3, [r4, #5]
 *   0x082caa0a  strb r3, [r0, #9]
 *   0x082caa0c  adds r1, r4, r2
 *   0x082caa0e  adds r0, #3
 *   0x082caa10  bl #0x8309de0
 *   0x082caa14  ldr r1, [r6]
 *   0x082caa16  mov r0, r7
 *   0x082caa18  bl #0x82bba60
 *   0x082caa1c  movs r2, #8
 *   0x082caa1e  movs r1, #0
 *   0x082caa20  add.w r0, r4, #0x248
 *   0x082caa24  bl #0x82665c0
 *   0x082caa28  movs r2, #0xa
 *   0x082caa2a  mov r1, r5
 *   0x082caa2c  mov r0, r8
 *   0x082caa2e  bl #0x82d32dc
 *   0x082caa32  movs r3, #4
 *   0x082caa34  b #0x82ca94e
 *   0x082caa36  movs r2, #5
 *   0x082caa38  mov r1, r5
 *   0x082caa3a  adds r0, r4, #4
 *   0x082caa3c  bl #0x82ca164
 *   0x082caa40  subs r0, #0
 *   0x082caa42  it ne
 *   0x082caa44  movs r0, #1
 *   0x082caa46  b #0x82ca9b2
 *   0x082caa48  ldrb.w r3, [r4, #0x39]
 *   0x082caa4c  lsls r2, r3, #0x1b
 *   0x082caa4e  bpl #0x82ca9c4
 *   0x082caa50  ldr r3, [pc, #0x34]
 *   0x082caa52  ldrb r3, [r3, #5]
 *   0x082caa54  lsls r3, r3, #0x1b
 *   0x082caa56  bpl #0x82ca9c4
 *   0x082caa58  ldrb r2, [r4, #5]
 *   0x082caa5a  cmp r2, #0
 *   0x082caa5c  bne #0x82ca9c4
 *   0x082caa5e  movs r3, #0x1d
 *   0x082caa60  str r2, [sp]
 *   0x082caa62  mov r1, r5
 *   0x082caa64  mov r0, r8
 *   0x082caa66  bl #0x82d31c8
 *   0x082caa6a  movs r3, #6
 *   0x082caa6c  b #0x82ca94e
 *   0x082caa6e  ldr r1, [pc, #0x1c]
 *   0x082caa70  ldr r0, [pc, #0x1c]
 *   0x082caa72  movw r2, #0x336
 *   0x082caa76  bl #0x8267dd4
 *   0x082caa7a  b #0x82ca950
 *   0x082caa7c  movs r0, #2
 *   0x082caa7e  b #0x82ca9b2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb96c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ca164(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3134(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082ca914(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082ca914;
L082ca914:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C97D9u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r8 = r4 + 0x000002E8u;
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082caa6e;
L082ca936:
    switch (r3) {
    case 0: goto L082ca942;
    case 1: goto L082ca954;
    case 2: goto L082ca98c;
    case 3: goto L082ca9ee;
    case 4: goto L082caa36;
    case 5: goto L082caa48;
    case 6: goto L082ca9c4;
    default: return r0; }
L082ca942:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r8;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca94e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082ca950:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca9b2;
L082ca954:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca97c;
L082ca95a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 180));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 588)) = (uint16_t)r3;
L082ca962:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000003Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r8;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca94e;
L082ca97c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca962;
L082ca984:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_082bb96c(r0, r1, r2, r3);
    goto L082ca962;
L082ca98c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 591));
    r0 = r0 + 0x00000324u;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r7 != 0) goto L082ca9b8;
L082ca99c:
    r0 = ext_082cc2b8(r0, r1, r2, r3);
    r3 = r7;
    r0 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d3134(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = r3;
L082ca9b2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ca9b8:
    r0 = ext_082cc2b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    r0 = sh_lsl(r3, 0x0000001Cu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ca9c8;
L082ca9c4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca9b2;
L082ca9c8:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca9c4;
L082ca9d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca9c4;
L082ca9d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 592));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca9c4;
L082ca9de:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca9c4;
L082ca9e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_082bb960(r0, r1, r2, r3);
    goto L082ca9c4;
L082ca9ee:
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082caa7c;
L082ca9fc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 591));
    r0 = r0 + r7;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r7;
    r0 = ext_082bba60(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000248u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r8;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca94e;
L082caa36:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082ca164(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    goto L082ca9b2;
L082caa48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    r2 = sh_lsl(r3, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca9c4;
L082caa50:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ca9c4;
L082caa58:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca9c4;
L082caa5e:
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = r5;
    r0 = r8;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca94e;
L082caa6e:
    r1 = 0x083304DDu;
    r0 = 0x0832E881u;
    r2 = 0x0336u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ca950;
L082caa7c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca9b2;
    return r0;
}
