/*
 * func_082d9840 — S865 CM4 image, flash 0x082D9840, 604 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d9840  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082d9844  ldr r3, [pc, #0x254]
 *   0x082d9846  ldr.w r4, [r3, #0x2ac]
 *   0x082d984a  mov r6, r0
 *   0x082d984c  mov r5, r3
 *   0x082d984e  cbz r4, #0x82d987a
 *   0x082d9850  mov.w r8, #0
 *   0x082d9854  strb.w r8, [r3, #0x29a]
 *   0x082d9858  str.w r8, [r3, #0x344]
 *   0x082d985c  ldr r0, [r0, #0xc]
 *   0x082d985e  adds r0, #0x48
 *   0x082d9860  bl #0x8308dc0
 *   0x082d9864  ldrh r2, [r4, #0x10]
 *   0x082d9866  ldrh r3, [r4, #0xe]
 *   0x082d9868  cmp r2, r3
 *   0x082d986a  bls #0x82d9880
 *   0x082d986c  subs r2, r2, r3
 *   0x082d986e  strh r2, [r4, #0x10]
 *   0x082d9870  ldrh r2, [r4]
 *   0x082d9872  add r3, r2
 *   0x082d9874  strh r3, [r4]
 *   0x082d9876  movs r3, #1
 *   0x082d9878  strb r3, [r4, #0xc]
 *   0x082d987a  add sp, #8
 *   0x082d987c  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082d9880  ldrh r3, [r4, #0x12]
 *   0x082d9882  strh r3, [r4]
 *   0x082d9884  add r3, r4
 *   0x082d9886  ldrsb.w r2, [r3, #4]
 *   0x082d988a  ldrb r7, [r3, #4]
 *   0x082d988c  cmp r2, #0
 *   0x082d988e  bge #0x82d98fc
 *   0x082d9890  ldrb.w r1, [r6, #0xfa]
 *   0x082d9894  ldr r3, [pc, #0x208]
 *   0x082d9896  adds r1, #1
 *   0x082d9898  ldrb r2, [r3]
 *   0x082d989a  uxtb r1, r1
 *   0x082d989c  strb.w r1, [r6, #0xfa]
 *   0x082d98a0  cbz r2, #0x82d98aa
 *   0x082d98a2  cmp r7, #0x81
 *   0x082d98a4  it eq
 *   0x082d98a6  strb.w r8, [r3]
 *   0x082d98aa  ldrsb.w r3, [r5, #0x154]
 *   0x082d98ae  cmp r3, #0
 *   0x082d98b0  itett ge
 *   0x082d98b2  ldrh r3, [r4]
 *   0x082d98b4  ldrb r0, [r6]
 *   0x082d98b6  adds r3, r3, r4
 *   0x082d98b8  ldrb r0, [r3, #-0x2]
 *   0x082d98bc  bl #0x8309c40
 *   0x082d98c0  cbz r0, #0x82d98c8
 *   0x082d98c2  movs r3, #0
 *   0x082d98c4  strb.w r3, [r6, #0xfa]
 *   0x082d98c8  ldr.w r3, [r5, #0x2e0]
 *   0x082d98cc  cmp r3, r4
 *   0x082d98ce  beq #0x82d98da
 *   0x082d98d0  ldr.w r3, [r5, #0x2e4]
 *   0x082d98d4  cmp r3, r4
 *   0x082d98d6  bne.w #0x82d9a26
 *   0x082d98da  mov r0, r7
 *   0x082d98dc  bl #0x8309fe0
 *   0x082d98e0  cbnz r0, #0x82d98ee
 *   0x082d98e2  ldr r1, [pc, #0x1c0]
 *   0x082d98e4  ldr r0, [pc, #0x1c0]
 *   0x082d98e6  movw r2, #0xd38
 *   0x082d98ea  bl #0x8267dd4
 *   0x082d98ee  mov r0, r7
 *   0x082d98f0  bl #0x83094d0
 *   0x082d98f4  movs r3, #0
 *   0x082d98f6  str.w r3, [r5, #0x2ac]
 *   0x082d98fa  b #0x82d987a
 *   0x082d98fc  cmp r7, #0x17
 *   0x082d98fe  bne #0x82d9926
 *   0x082d9900  ldr r3, [pc, #0x1a8]
 *   0x082d9902  ldrb r3, [r3]
 *   0x082d9904  cbz r3, #0x82d991e
 *   0x082d9906  ldr r3, [pc, #0x1a8]
 *   0x082d9908  ldrb r3, [r3]
 *   0x082d990a  cbz r3, #0x82d991e
 *   0x082d990c  movw r3, #0x101c
 *   0x082d9910  ldr r3, [r5, r3]
 *   0x082d9912  ldrh r3, [r3, #0x16]
 *   0x082d9914  cmp r3, #0xff
 *   0x082d9916  ittt eq
 *   0x082d9918  ldr r3, [r6, #4]
 *   0x082d991a  movs r2, #1
 *   0x082d991c  strb r2, [r3, #0xe]
 *   0x082d991e  movs r3, #0
 *   0x082d9920  strb.w r3, [r5, #0x274]
 *   0x082d9924  b #0x82d98c8
 *   0x082d9926  cmp r7, #0xd
 *   0x082d9928  bne #0x82d993a
 *   0x082d992a  bl #0x830a0e0
 *   0x082d992e  adds r0, #0xf0
 *   0x082d9930  bic r0, r0, #0xf0000000
 *   0x082d9934  str.w r0, [r5, #0x270]
 *   0x082d9938  b #0x82d98c8
 *   0x082d993a  cmp r7, #4
 *   0x082d993c  beq #0x82d9a22
 *   0x082d993e  cmp r7, #0x22
 *   0x082d9940  bne #0x82d99bc
 *   0x082d9942  ldrb.w r3, [r5, #0x364]
 *   0x082d9946  and r2, r3, #5
 *   0x082d994a  cmp r2, #5
 *   0x082d994c  bne #0x82d99ae
 *   0x082d994e  ldr r3, [pc, #0x164]
 *   0x082d9950  ldrb.w r1, [r6, #0x192]
 *   0x082d9954  ldrb.w r2, [r3, #0x3c6]
 *   0x082d9958  bfi r2, r1, #6, #2
 *   0x082d995c  strb.w r2, [r3, #0x3c6]
 *   0x082d9960  ldrb.w r1, [r6, #0x191]
 *   0x082d9964  ldrb.w r2, [r3, #0x3c4]
 *   0x082d9968  bfi r2, r1, #2, #2
 *   0x082d996c  strb.w r2, [r3, #0x3c4]
 *   0x082d9970  ldrb.w r1, [r6, #0x1a0]
 *   0x082d9974  ldrb.w r2, [r3, #0x3c5]
 *   0x082d9978  bfi r2, r1, #4, #4
 *   0x082d997c  strb.w r2, [r3, #0x3c5]
 *   0x082d9980  ldrb.w r1, [r6, #0x1a0]
 *   0x082d9984  ldrb.w r2, [r3, #0x3c7]
 *   0x082d9988  bfi r2, r1, #4, #4
 *   0x082d998c  strb.w r2, [r3, #0x3c7]
 *   0x082d9990  strb.w r8, [r5, #0x364]
 *   0x082d9994  ldr r3, [pc, #0x120]
 *   0x082d9996  ldr r1, [pc, #0x124]
 *   0x082d9998  mov.w r2, #-1
 *   0x082d999c  str r2, [r3]
 *   0x082d999e  str r0, [sp]
 *   0x082d99a0  ldrb.w r3, [r5, #0x364]
 *   0x082d99a4  movs r2, #2
 *   0x082d99a6  movs r0, #1
 *   0x082d99a8  bl #0x81fd344
 *   0x082d99ac  b #0x82d98c8
 *   0x082d99ae  bic r3, r3, #1
 *   0x082d99b2  orr r3, r3, #2
 *   0x082d99b6  strb.w r3, [r5, #0x364]
 *   0x082d99ba  b #0x82d9994
 *   0x082d99bc  cmp r7, #6
 *   0x082d99be  bne #0x82d99e8
 *   0x082d99c0  ldrb.w r2, [r5, #0x154]
 *   0x082d99c4  lsls r0, r2, #0x1a
 *   0x082d99c6  bmi.w #0x82d98c8
 *   0x082d99ca  lsls r1, r2, #0x18
 *   0x082d99cc  bpl.w #0x82d98c8
 *   0x082d99d0  ldrb r2, [r3, #8]
 *   0x082d99d2  tst.w r2, #0xfd
 *   0x082d99d6  bne.w #0x82d98c8
 *   0x082d99da  ldr.w r1, [r3, #0x11]
 *   0x082d99de  add.w r0, r6, #0x150
 *   0x082d99e2  bl #0x8309f50
 *   0x082d99e6  b #0x82d98c8
 *   0x082d99e8  cmp r7, #0x1c
 *   0x082d99ea  bne.w #0x82d98c8
 *   0x082d99ee  ldr r2, [pc, #0xd0]
 *   0x082d99f0  ldrb r3, [r2]
 *   0x082d99f2  cmp r3, #9
 *   0x082d99f4  bne #0x82d9a02
 *   0x082d99f6  ldr r1, [pc, #0xcc]
 *   0x082d99f8  movs r2, #0
 *   0x082d99fa  mov r0, r2
 *   0x082d99fc  bl #0x81fd344
 *   0x082d9a00  b #0x82d98c8
 *   0x082d9a02  cmp r3, #4
 *   0x082d9a04  bne #0x82d9a16
 *   0x082d9a06  movs r3, #6
 *   0x082d9a08  movs r0, #0
 *   0x082d9a0a  strb r3, [r2]
 *   0x082d9a0c  bl #0x83094f0
 *   0x082d9a10  ldr r1, [pc, #0xb4]
 *   0x082d9a12  movs r2, #0
 *   0x082d9a14  b #0x82d99fa
 *   0x082d9a16  ldr r1, [pc, #0xb4]
 *   0x082d9a18  movs r2, #1
 *   0x082d9a1a  movs r0, #0
 *   0x082d9a1c  bl #0x81fd344
 *   0x082d9a20  b #0x82d98c8
 *   0x082d9a22  movs r7, #3
 *   0x082d9a24  b #0x82d98c8
 *   0x082d9a26  ldrh r3, [r4]
 *   0x082d9a28  add r3, r4
 *   0x082d9a2a  ldrb r2, [r3, #-0x1]
 *   0x082d9a2e  ubfx r3, r2, #1, #1
 *   0x082d9a32  lsls r2, r2, #0x1e
 *   0x082d9a34  bpl #0x82d9a50
 *   0x082d9a36  ldrb.w r3, [r5, #0x154]
 *   0x082d9a3a  and r3, r3, #0x21
 *   0x082d9a3e  cmp r3, #0x21
 *   0x082d9a40  ite ne
 *   0x082d9a42  ldrb r0, [r6]
 *   0x082d9a44  movs r0, #0xff
 *   0x082d9a46  mov r2, r4
 *   0x082d9a48  movs r1, #0xb
 *   0x082d9a4a  bl #0x8308c00
 *   0x082d9a4e  b #0x82d98f4
 *   0x082d9a50  movw r2, #0x1011
 *   0x082d9a54  ldrb r2, [r5, r2]
 *   0x082d9a56  cmp r2, #0xff
 *   0x082d9a58  beq #0x82d9a6a
 *   0x082d9a5a  movw r3, #0x1012
 *   0x082d9a5e  ldrb r3, [r5, r3]
 *   0x082d9a60  subs r3, #1
 *   0x082d9a62  cmp r3, #1
 *   0x082d9a64  ite hi
 *   0x082d9a66  movs r3, #0
 *   0x082d9a68  movs r3, #1
 *   0x082d9a6a  cbz r3, #0x82d9a94
 *   0x082d9a6c  and r7, r7, #0xfb
 *   0x082d9a70  cmp r7, #0x10
 *   0x082d9a72  bne #0x82d9a94
 *   0x082d9a74  mov.w r3, #0x1b4
 *   0x082d9a78  mla r2, r3, r2, r5
 *   0x082d9a7c  ldr.w r2, [r2, #0x610]
 *   0x082d9a80  cbz r2, #0x82d9a94
 *   0x082d9a82  ldrb r1, [r2, #0x16]
 *   0x082d9a84  ldr r3, [r2, #0x10]
 *   0x082d9a86  movw r2, #0x1014
 *   0x082d9a8a  sub.w r3, r3, r1, lsl #1
 *   0x082d9a8e  bic r3, r3, #0xf0000000
 *   0x082d9a92  str r3, [r5, r2]
 *   0x082d9a94  mov r0, r4
 *   0x082d9a96  bl #0x8309150
 *   0x082d9a9a  b #0x82d98f4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083094d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083094f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fe0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082d9840(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d9840;
L082d9840:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04025B98u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    r6 = r0;
    r5 = r3;
    if (r4 == 0) goto L082d987a;
L082d9850:
    r8 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 666)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 836)) = (uint32_t)r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08308dc0(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d9880;
L082d986c:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
L082d987a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d9880:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = r3 + r4;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082d98fc;
L082d9890:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250));
    r3 = 0x14246010u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250)) = (uint8_t)r1;
    if (r2 == 0) goto L082d98aa;
L082d98a2:
    { int64_t _d = (int64_t)(r7) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000081u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r8;
    }
L082d98aa:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 340)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    }
    if ((fN != fV)) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    }
    if ((fN == fV)) {
        r3 = r3 + r4;
    }
    if ((fN == fV)) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    }
    r0 = ext_08309c40(r0, r1, r2, r3);
    if (r0 == 0) goto L082d98c8;
L082d98c2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250)) = (uint8_t)r3;
L082d98c8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 736));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d98da;
L082d98d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 740));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a26;
L082d98da:
    r0 = r7;
    r0 = ext_08309fe0(r0, r1, r2, r3);
    if (r0 != 0) goto L082d98ee;
L082d98e2:
    r1 = 0x08331116u;
    r0 = 0x0832E881u;
    r2 = 0x0D38u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d98ee:
    r0 = r7;
    r0 = ext_083094d0(r0, r1, r2, r3);
L082d98f4:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 684)) = (uint32_t)r3;
    goto L082d987a;
L082d98fc:
    { int64_t _d = (int64_t)(r7) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000017u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9926;
L082d9900:
    r3 = 0x142423F4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082d991e;
L082d9906:
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082d991e;
L082d990c:
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    }
    if (fZ) {
        r2 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    }
L082d991e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 628)) = (uint8_t)r3;
    goto L082d98c8;
L082d9926:
    { int64_t _d = (int64_t)(r7) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Du)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d993a;
L082d992a:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x000000F0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000F0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = (r0 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 624)) = (uint32_t)r0;
    goto L082d98c8;
L082d993a:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d9a22;
L082d993e:
    { int64_t _d = (int64_t)(r7) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000022u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99bc;
L082d9942:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868));
    r2 = (r3 & 0x00000005u);
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99ae;
L082d994e:
    r3 = 0x04297350u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 402));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966));
    r2 = (r2 & ~0x000000C0u) | ((r1 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 401));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964));
    r2 = (r2 & ~0x0000000Cu) | ((r1 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868)) = (uint8_t)r8;
L082d9994:
    r3 = 0x14208D00u;
    r1 = 0x060CE001u;
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d99ae:
    r3 = (r3 & ~0x00000001u);
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868)) = (uint8_t)r3;
    goto L082d9994;
L082d99bc:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99e8;
L082d99c0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r0 = sh_lsl(r2, 0x0000001Au);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d98c8;
L082d99ca:
    r1 = sh_lsl(r2, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d98c8;
L082d99d0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    _res = (r2 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d98c8;
L082d99da:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r0 = r6 + 0x00000150u;
    r0 = ext_08309f50(r0, r1, r2, r3);
    goto L082d98c8;
L082d99e8:
    { int64_t _d = (int64_t)(r7) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000001Cu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d98c8;
L082d99ee:
    r2 = 0x14244D3Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a02;
L082d99f6:
    r1 = 0x060CE04Au;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d99fa:
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d9a02:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a16;
L082d9a06:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_083094f0(r0, r1, r2, r3);
    r1 = 0x060CE088u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d99fa;
L082d9a16:
    r1 = 0x060CE0C3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d9a22:
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d98c8;
L082d9a26:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r3 = (r2 >> 1) & 0x00000001u;
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d9a50;
L082d9a36:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r3 = (r3 & 0x00000021u);
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    }
    if (fZ) {
        r0 = 0x000000FFu;
    }
    r2 = r4;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308c00(r0, r1, r2, r3);
    goto L082d98f4;
L082d9a50:
    r2 = 0x1011u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d9a6a;
L082d9a5a:
    r3 = 0x1012u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000001u;
    }
L082d9a6a:
    if (r3 == 0) goto L082d9a94;
L082d9a6c:
    r7 = (r7 & 0x000000FBu);
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a94;
L082d9a74:
    r3 = 0x000001B4u;
    r2 = r3 * r2 + r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    if (r2 == 0) goto L082d9a94;
L082d9a82:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r2 = 0x1014u;
    r3 = r3 - sh_lsl(r1, 1u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r2)) = (uint32_t)r3;
L082d9a94:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d98f4;
    return r0;
}
