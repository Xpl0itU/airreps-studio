/*
 * func_081e80fc — S865 CM4 image, flash 0x081E80FC, 686 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e80fc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081e8100  mov r4, r0
 *   0x081e8102  ldr r0, [pc, #0x2a8]
 *   0x081e8104  mov r6, r1
 *   0x081e8106  mov r8, r2
 *   0x081e8108  ldr r1, [r0, #8]
 *   0x081e810a  movs r2, #0x1c
 *   0x081e810c  muls r2, r4, r2
 *   0x081e810e  adds r5, r1, r2
 *   0x081e8110  ldr r2, [r1, r2]
 *   0x081e8112  ldr r7, [r5, #0x14]
 *   0x081e8114  ldr r2, [r2, #4]
 *   0x081e8116  movs r1, #0xc
 *   0x081e8118  muls r1, r6, r1
 *   0x081e811a  sub sp, #0x6c
 *   0x081e811c  ldrh r1, [r7, r1]
 *   0x081e811e  str r5, [sp, #0x1c]
 *   0x081e8120  subs r2, #0xc
 *   0x081e8122  subs r2, r2, r1
 *   0x081e8124  str r2, [sp, #0x14]
 *   0x081e8126  mov r5, r3
 *   0x081e8128  movs r7, #0
 *   0x081e812a  add.w sb, r0, #0xb4
 *   0x081e812e  ldr r3, [sp, #0x14]
 *   0x081e8130  cmp r7, r3
 *   0x081e8132  bge #0x81e8188
 *   0x081e8134  movs r3, #0x14
 *   0x081e8136  str r3, [sp]
 *   0x081e8138  mov r2, r7
 *   0x081e813a  add r3, sp, #0x40
 *   0x081e813c  mov r1, r6
 *   0x081e813e  mov r0, r4
 *   0x081e8140  bl #0x81e85e0
 *   0x081e8144  ldrb.w r2, [sp, #0x47]
 *   0x081e8148  ldrb.w r3, [sp, #0x46]
 *   0x081e814c  add r3, r2
 *   0x081e814e  ldrh.w r2, [sp, #0x48]
 *   0x081e8152  adds r3, #0x16
 *   0x081e8154  add.w fp, r3, r2
 *   0x081e8158  ldr r3, [sp, #0x14]
 *   0x081e815a  cmp r3, fp
 *   0x081e815c  blt #0x81e816a
 *   0x081e815e  ldr r2, [sp, #0x14]
 *   0x081e8160  add.w r3, r7, fp
 *   0x081e8164  cmp r3, r2
 *   0x081e8166  str r3, [sp, #0x24]
 *   0x081e8168  ble #0x81e8190
 *   0x081e816a  mov r0, r4
 *   0x081e816c  bl #0x81e84ac
 *   0x081e8170  ldrb.w r3, [sp, #0x40]
 *   0x081e8174  str r3, [sp, #8]
 *   0x081e8176  ldr r3, [sp, #0x14]
 *   0x081e8178  ldr r0, [pc, #0x234]
 *   0x081e817a  strd fp, r3, [sp]
 *   0x081e817e  mov r2, r6
 *   0x081e8180  mov r3, r7
 *   0x081e8182  movs r1, #5
 *   0x081e8184  bl #0x81e5f40
 *   0x081e8188  mov r0, r5
 *   0x081e818a  add sp, #0x6c
 *   0x081e818c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081e8190  ldrb.w r2, [sp, #0x40]
 *   0x081e8194  cmp r2, #0xfc
 *   0x081e8196  beq #0x81e81b6
 *   0x081e8198  bhi #0x81e81ac
 *   0x081e819a  cmp r2, #0xf8
 *   0x081e819c  beq #0x81e822a
 *   0x081e819e  ldr r0, [pc, #0x214]
 *   0x081e81a0  str r7, [sp]
 *   0x081e81a2  mov r3, r6
 *   0x081e81a4  movs r1, #3
 *   0x081e81a6  bl #0x81e5f68
 *   0x081e81aa  b #0x81e8188
 *   0x081e81ac  adds r3, r2, #2
 *   0x081e81ae  uxtb r3, r3
 *   0x081e81b0  cmp r3, #1
 *   0x081e81b2  bls #0x81e8188
 *   0x081e81b4  b #0x81e819e
 *   0x081e81b6  ldrh.w r3, [sp, #0x42]
 *   0x081e81ba  ldrb.w r2, [sp, #0x4a]
 *   0x081e81be  ldrb.w r1, [sp, #0x41]
 *   0x081e81c2  cmp r3, #0xff
 *   0x081e81c4  ittt ne
 *   0x081e81c6  lsls r3, r3, #8
 *   0x081e81c8  uxth r3, r3
 *   0x081e81ca  adds r2, r2, r3
 *   0x081e81cc  add.w r3, r2, r2, lsl #2
 *   0x081e81d0  str r3, [sp, #0x28]
 *   0x081e81d2  ldr r3, [sp, #0x1c]
 *   0x081e81d4  ldr r2, [sp, #0x28]
 *   0x081e81d6  ldr r3, [r3, #0x10]
 *   0x081e81d8  add r3, r2
 *   0x081e81da  it ne
 *   0x081e81dc  mov.w sl, #0
 *   0x081e81e0  ldrb r2, [r3, #1]
 *   0x081e81e2  ldrh r3, [r3, #2]
 *   0x081e81e4  it eq
 *   0x081e81e6  mov.w sl, #1
 *   0x081e81ea  cmp r1, r2
 *   0x081e81ec  bne #0x81e81f6
 *   0x081e81ee  ldrh.w r1, [sp, #0x44]
 *   0x081e81f2  cmp r1, r3
 *   0x081e81f4  beq #0x81e822e
 *   0x081e81f6  strd r3, fp, [sp, #4]
 *   0x081e81fa  ldr r0, [pc, #0x1bc]
 *   0x081e81fc  str r2, [sp]
 *   0x081e81fe  mov r3, r7
 *   0x081e8200  mov r2, r6
 *   0x081e8202  movs r1, #5
 *   0x081e8204  bl #0x81e5f68
 *   0x081e8208  movs r3, #0xf8
 *   0x081e820a  strb.w r3, [sp, #0x3d]
 *   0x081e820e  movs r3, #1
 *   0x081e8210  str r3, [sp]
 *   0x081e8212  mov r2, r7
 *   0x081e8214  mov r1, r6
 *   0x081e8216  mov r0, r4
 *   0x081e8218  add.w r3, sp, #0x3d
 *   0x081e821c  bl #0x81e858c
 *   0x081e8220  mov r2, fp
 *   0x081e8222  mov r1, r6
 *   0x081e8224  mov r0, r4
 *   0x081e8226  bl #0x81e8bd4
 *   0x081e822a  ldr r7, [sp, #0x24]
 *   0x081e822c  b #0x81e812e
 *   0x081e822e  movs r2, #0x14
 *   0x081e8230  add r1, sp, #0x40
 *   0x081e8232  add r0, sp, #0x54
 *   0x081e8234  bl #0x8309de0
 *   0x081e8238  strb.w r8, [sp, #0x55]
 *   0x081e823c  strh.w r5, [sp, #0x58]
 *   0x081e8240  cmp.w sl, #0
 *   0x081e8244  beq #0x81e824e
 *   0x081e8246  mov.w r3, #0xff00
 *   0x081e824a  strh.w r3, [sp, #0x56]
 *   0x081e824e  bl #0x81e61a8
 *   0x081e8252  ldrh.w r3, [sp, #0x44]
 *   0x081e8256  mov r2, r6
 *   0x081e8258  adds r3, #0x14
 *   0x081e825a  mov r1, r4
 *   0x081e825c  add r0, sp, #0x54
 *   0x081e825e  bl #0x81e6658
 *   0x081e8262  strh.w r0, [sp, #0x3e]
 *   0x081e8266  bl #0x81e61f0
 *   0x081e826a  movs r3, #0xfe
 *   0x081e826c  strb.w r3, [sp, #0x3d]
 *   0x081e8270  movs r3, #1
 *   0x081e8272  str r3, [sp]
 *   0x081e8274  mov r2, r5
 *   0x081e8276  add.w r3, sp, #0x3d
 *   0x081e827a  mov r1, r8
 *   0x081e827c  mov r0, r4
 *   0x081e827e  bl #0x81e858c
 *   0x081e8282  movs r3, #0x13
 *   0x081e8284  str r3, [sp]
 *   0x081e8286  adds r2, r5, #1
 *   0x081e8288  add.w r3, sp, #0x55
 *   0x081e828c  mov r1, r8
 *   0x081e828e  mov r0, r4
 *   0x081e8290  bl #0x81e858c
 *   0x081e8294  add.w r3, r7, #0x14
 *   0x081e8298  str r3, [sp, #0x2c]
 *   0x081e829a  add.w r3, r5, #0x14
 *   0x081e829e  ldrb.w r2, [sp, #0x47]
 *   0x081e82a2  str r3, [sp, #0x34]
 *   0x081e82a4  ldrb.w r3, [sp, #0x46]
 *   0x081e82a8  ldr.w sl, [sp, #0x2c]
 *   0x081e82ac  add r3, r2
 *   0x081e82ae  ldrh.w r2, [sp, #0x48]
 *   0x081e82b2  add r3, r2
 *   0x081e82b4  str r3, [sp, #0x18]
 *   0x081e82b6  asrs r3, r3, #7
 *   0x081e82b8  str r3, [sp, #0x30]
 *   0x081e82ba  movs r3, #0
 *   0x081e82bc  str r3, [sp, #0x20]
 *   0x081e82be  ldr r3, [sp, #0x30]
 *   0x081e82c0  ldr r2, [sp, #0x20]
 *   0x081e82c2  cmp r3, r2
 *   0x081e82c4  bgt #0x81e8372
 *   0x081e82c6  bic.w r7, r3, r3, asr #31
 *   0x081e82ca  ldr r3, [sp, #0x18]
 *   0x081e82cc  ands sl, r3, #0x7f
 *   0x081e82d0  lsl.w r7, r7, #7
 *   0x081e82d4  beq #0x81e8312
 *   0x081e82d6  movs r2, #0x80
 *   0x081e82d8  movs r1, #0
 *   0x081e82da  mov r0, sb
 *   0x081e82dc  bl #0x82665c0
 *   0x081e82e0  ldr r3, [sp, #0x18]
 *   0x081e82e2  ldr r2, [sp, #0x2c]
 *   0x081e82e4  rsbs r3, r3, #0
 *   0x081e82e6  and r3, r3, #0x7f
 *   0x081e82ea  it pl
 *   0x081e82ec  rsb.w sl, r3, #0
 *   0x081e82f0  add r2, r7
 *   0x081e82f2  mov r3, sb
 *   0x081e82f4  mov r1, r6
 *   0x081e82f6  mov r0, r4
 *   0x081e82f8  str.w sl, [sp]
 *   0x081e82fc  bl #0x81e85e0
 *   0x081e8300  ldr r2, [sp, #0x34]
 *   0x081e8302  str.w sl, [sp]
 *   0x081e8306  mov r3, sb
 *   0x081e8308  add r2, r7
 *   0x081e830a  mov r1, r8
 *   0x081e830c  mov r0, r4
 *   0x081e830e  bl #0x81e858c
 *   0x081e8312  ldrb.w r3, [sp, #0x47]
 *   0x081e8316  ldrb.w r2, [sp, #0x46]
 *   0x081e831a  add r2, r3
 *   0x081e831c  ldrh.w r3, [sp, #0x48]
 *   0x081e8320  adds r2, #0x14
 *   0x081e8322  add r2, r3
 *   0x081e8324  movs r3, #2
 *   0x081e8326  str r3, [sp]
 *   0x081e8328  add r2, r5
 *   0x081e832a  add.w r3, sp, #0x3e
 *   0x081e832e  mov r1, r8
 *   0x081e8330  mov r0, r4
 *   0x081e8332  bl #0x81e858c
 *   0x081e8336  movs r3, #0xfc
 *   0x081e8338  strb.w r3, [sp, #0x3d]
 *   0x081e833c  movs r3, #1
 *   0x081e833e  str r3, [sp]
 *   0x081e8340  mov r2, r5
 *   0x081e8342  add.w r3, sp, #0x3d
 *   0x081e8346  mov r1, r8
 *   0x081e8348  mov r0, r4
 *   0x081e834a  bl #0x81e858c
 *   0x081e834e  mov r2, fp
 *   0x081e8350  mov r1, r8
 *   0x081e8352  mov r0, r4
 *   0x081e8354  bl #0x81e8c14
 *   0x081e8358  bl #0x81e61a8
 *   0x081e835c  ldr r3, [sp, #0x1c]
 *   0x081e835e  ldr r0, [r3, #0x10]
 *   0x081e8360  ldr r3, [sp, #0x28]
 *   0x081e8362  add r1, sp, #0x54
 *   0x081e8364  add r0, r3
 *   0x081e8366  add r5, fp
 *   0x081e8368  bl #0x81e68e0
 *   0x081e836c  bl #0x81e61f0
 *   0x081e8370  b #0x81e822a
 *   0x081e8372  movs r2, #0x80
 *   0x081e8374  movs r1, #0
 *   0x081e8376  mov r0, sb
 *   0x081e8378  bl #0x82665c0
 *   0x081e837c  movs r3, #0x80
 *   0x081e837e  mov r2, sl
 *   0x081e8380  str r3, [sp]
 *   0x081e8382  mov r1, r6
 *   0x081e8384  mov r3, sb
 *   0x081e8386  mov r0, r4
 *   0x081e8388  bl #0x81e85e0
 *   0x081e838c  movs r3, #0x80
 *   0x081e838e  subs r2, r5, r7
 *   0x081e8390  str r3, [sp]
 *   0x081e8392  add r2, sl
 *   0x081e8394  mov r3, sb
 *   0x081e8396  mov r1, r8
 *   0x081e8398  mov r0, r4
 *   0x081e839a  bl #0x81e858c
 *   0x081e839e  ldr r3, [sp, #0x20]
 *   0x081e83a0  adds r3, #1
 *   0x081e83a2  str r3, [sp, #0x20]
 *   0x081e83a4  add.w sl, sl, #0x80
 *   0x081e83a8  b #0x81e82be
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e68e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e84ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e858c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e85e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8bd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8c14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081e80fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e80fc;
L081e80fc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x14230368u;
    r6 = r1;
    r8 = r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + r1));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r5 = r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 + 0x000000B4u;
L081e812e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e8188;
L081e8134:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r7;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000040u;
    r1 = r6;
    r0 = r4;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 951));
    r3 = *(volatile uint8_t *)((_frame + 950));
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)((_frame + 952));
    { uint64_t _s = (uint64_t)(r3) + (0x00000016u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000016u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r11 = r3 + r2;
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e816a;
L081e815e:
    r2 = *(volatile uint32_t *)((_frame + 900));
    r3 = r7 + r11;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    if ((fZ || (fN != fV))) goto L081e8190;
L081e816a:
    r0 = r4;
    r0 = ext_081e84ac(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 944));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 900));
    r0 = 0x0601BA04u;
    *(volatile uint32_t *)((_frame + 880)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 880)) + 4) = r3;
    r2 = r6;
    r3 = r7;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f40(r0, r1, r2, r3);
L081e8188:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e8190:
    r2 = *(volatile uint8_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r2) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FCu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e81b6;
L081e8198:
    if ((fC && !fZ)) goto L081e81ac;
L081e819a:
    { int64_t _d = (int64_t)(r2) - (0x000000F8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F8u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e822a;
L081e819e:
    r0 = 0x0601C8CBu;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r7;
    r3 = r6;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    goto L081e8188;
L081e81ac:
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e8188;
L081e81b4:
    goto L081e819e;
L081e81b6:
    r3 = *(volatile uint16_t *)((_frame + 946));
    r2 = *(volatile uint8_t *)((_frame + 954));
    r1 = *(volatile uint8_t *)((_frame + 945));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 << (0x00000008u & 0xFFu);
    }
    if (!fZ) {
        r3 = r3 & 0xFFFFu;
    }
    if (!fZ) {
        r2 = r2 + r3;
    }
    r3 = r2 + sh_lsl(r2, 2u);
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = *(volatile uint32_t *)((_frame + 920));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = r3 + r2;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r10 = 0x00000000u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e81f6;
L081e81ee:
    r1 = *(volatile uint16_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e822e;
L081e81f6:
    *(volatile uint32_t *)((_frame + 884)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 884)) + 4) = r11;
    r0 = 0x0601C915u;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r3 = r7;
    r2 = r6;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r3 = 0x000000F8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r7;
    r1 = r6;
    r0 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r2 = r11;
    r1 = r6;
    r0 = r4;
    r0 = ext_081e8bd4(r0, r1, r2, r3);
L081e822a:
    r7 = *(volatile uint32_t *)((_frame + 916));
    goto L081e812e;
L081e822e:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000040u;
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r8;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r5;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e824e;
L081e8246:
    r3 = 0x0000FF00u;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
L081e824e:
    r0 = ext_081e61a8(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 948));
    r2 = r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = ext_081e6658(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 942)) = (uint16_t)r0;
    r0 = ext_081e61f0(r0, r1, r2, r3);
    r3 = 0x000000FEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000055u;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = r7 + 0x00000014u;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = r5 + 0x00000014u;
    r2 = *(volatile uint8_t *)((_frame + 951));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 950));
    r10 = *(volatile uint32_t *)((_frame + 924));
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)((_frame + 952));
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = sh_asr(r3, 0x00000007u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
L081e82be:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r2 = *(volatile uint32_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e8372;
L081e82c6:
    r7 = (r3 & ~sh_asr(r3, 31u));
    r3 = *(volatile uint32_t *)((_frame + 904));
    r10 = (r3 & 0x0000007Fu);
    _res = r10;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 << (0x00000007u & 0xFFu);
    if (fZ) goto L081e8312;
L081e82d6:
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 904));
    r2 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000007Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r10 = 0x00000000u - r3;
    }
    r2 = r2 + r7;
    r3 = r9;
    r1 = r6;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r10;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r10;
    r3 = r9;
    r2 = r2 + r7;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
L081e8312:
    r3 = *(volatile uint8_t *)((_frame + 951));
    r2 = *(volatile uint8_t *)((_frame + 950));
    r2 = r2 + r3;
    r3 = *(volatile uint16_t *)((_frame + 952));
    { uint64_t _s = (uint64_t)(r2) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 + r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r2 + r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Eu;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r2 = r11;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e8c14(r0, r1, r2, r3);
    r0 = ext_081e61a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 908));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = *(volatile uint32_t *)((_frame + 920));
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = r0 + r3;
    r5 = r5 + r11;
    r0 = ext_081e68e0(r0, r1, r2, r3);
    r0 = ext_081e61f0(r0, r1, r2, r3);
    goto L081e822a;
L081e8372:
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r10;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r1 = r6;
    r3 = r9;
    r0 = r4;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r2 + r10;
    r3 = r9;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 912));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r10 = r10 + 0x00000080u;
    goto L081e82be;
    return r0;
}
