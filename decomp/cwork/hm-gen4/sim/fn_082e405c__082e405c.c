/*
 * fn_082e405c — S865 CM4 image, flash 0x082E405C, 153646 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082e405c  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e4060  ldrh r4, [r0]
 *   0x082e4062  ldr.w r8, [pc, #0x148]
 *   0x082e4066  add r4, r0
 *   0x082e4068  mov r6, r0
 *   0x082e406a  ldrb r3, [r4, #-0x2]
 *   0x082e406e  subs r3, #5
 *   0x082e4070  uxtb r2, r3
 *   0x082e4072  mov.w r3, #0x170
 *   0x082e4076  muls r3, r2, r3
 *   0x082e4078  add.w r1, r3, #0x15c0
 *   0x082e407c  movw r2, #0x1664
 *   0x082e4080  add r3, r8
 *   0x082e4082  adds r1, #0x14
 *   0x082e4084  ldrh r3, [r3, r2]
 *   0x082e4086  strh r3, [r4, #0xc]
 *   0x082e4088  ldrb r3, [r4, #4]
 *   0x082e408a  movs r2, #1
 *   0x082e408c  bfi r3, r2, #5, #3
 *   0x082e4090  strb r3, [r4, #4]
 *   0x082e4092  ldrb.w r3, [r4, #0x24]
 *   0x082e4096  add r1, r8
 *   0x082e4098  adds r7, r4, #6
 *   0x082e409a  cmp r3, #0
 *   0x082e409c  beq #0x82e413a
 *   0x082e409e  ldrb r3, [r4, #3]
 *   0x082e40a0  mov.w r5, #0x134
 *   0x082e40a4  muls r5, r3, r5
 *   0x082e40a6  add.w sb, r8, r5
 *   0x082e40aa  add.w r2, r5, #0x2c8
 *   0x082e40ae  mov r3, r4
 *   0x082e40b0  add r2, r8
 *   0x082e40b2  add.w r0, r8, #0xc
 *   0x082e40b6  bl #0x8309c60
 *   0x082e40ba  ldrb.w r2, [sb, #0x2cc]
 *   0x082e40be  ldrb r3, [r4, #4]
 *   0x082e40c0  bfi r3, r2, #0, #4
 *   0x082e40c4  strb r3, [r4, #4]
 *   0x082e40c6  ldr.w r3, [sb, #0x2d4]
 *   0x082e40ca  ldrb r3, [r3, #8]
 *   0x082e40cc  ubfx r3, r3, #1, #1
 *   0x082e40d0  adds r3, #1
 *   0x082e40d2  strb r3, [r4, #5]
 *   0x082e40d4  ldrh.w r3, [sb, #0x320]
 *   0x082e40d8  strh r3, [r4, #0xe]
 *   0x082e40da  ldrb.w r2, [sb, #0x2cd]
 *   0x082e40de  ldrb r3, [r4, #4]
 *   0x082e40e0  addw r1, r5, #0x2ce
 *   0x082e40e4  bfi r3, r2, #4, #1
 *   0x082e40e8  strb r3, [r4, #4]
 *   0x082e40ea  add r1, r8
 *   0x082e40ec  movs r2, #6
 *   0x082e40ee  mov r0, r7
 *   0x082e40f0  str r1, [sp, #4]
 *   0x082e40f2  bl #0x8309de0
 *   0x082e40f6  ldr r1, [sp, #4]
 *   0x082e40f8  ldrb.w r0, [sb, #0x2cd]
 *   0x082e40fc  bl #0x8309070
 *   0x082e4100  movw r3, #0x1a7c
 *   0x082e4104  ldrb.w r3, [r8, r3]
 *   0x082e4108  cbz r3, #0x82e412e
 *   0x082e410a  cmp r0, #0xff
 *   0x082e410c  beq #0x82e412e
 *   0x082e410e  ldrb r3, [r4, #4]
 *   0x082e4110  orr r3, r3, #0x10
 *   0x082e4114  strb r3, [r4, #4]
 *   0x082e4116  ldr r3, [pc, #0x90]
 *   0x082e4118  sxth r1, r0
 *   0x082e411a  ldr r0, [r3]
 *   0x082e411c  add.w r1, r1, r1, lsl #1
 *   0x082e4120  add.w r1, r0, r1, lsl #4
 *   0x082e4124  movs r2, #6
 *   0x082e4126  add r1, r2
 *   0x082e4128  mov r0, r7
 *   0x082e412a  bl #0x8309de0
 *   0x082e412e  mov r0, r6
 *   0x082e4130  add sp, #0xc
 *   0x082e4132  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e4136  b.w #0x8309880
 *   0x082e413a  ldrb.w fp, [r4, #1]
 *   0x082e413e  ldrb.w sb, [r4, #2]
 *   0x082e4142  ldr.w sl, [pc, #0x6c]
 *   0x082e4146  movs r5, #0xf8
 *   0x082e4148  rsb r2, sb, sb, lsl #3
 *   0x082e414c  mla r0, r5, fp, r8
 *   0x082e4150  mla r8, r5, fp, r8
 *   0x082e4154  mov r3, r4
 *   0x082e4156  add.w r2, sl, r2, lsl #4
 *   0x082e415a  add.w r0, r0, #0x648
 *   0x082e415e  bl #0x82e4570
 *   0x082e4162  ldr.w r3, [r8, #0x6f0]
 *   0x082e4166  ldrb r2, [r4, #4]
 *   0x082e4168  ldrb.w r3, [r3, #0x2d]
 *   0x082e416c  lsrs r3, r3, #4
 *   0x082e416e  bfi r2, r3, #0, #4
 *   0x082e4172  strb r2, [r4, #4]
 *   0x082e4174  ldrb.w r3, [r8, #0x6e6]
 *   0x082e4178  adds r3, #1
 *   0x082e417a  strb r3, [r4, #5]
 *   0x082e417c  ldr.w r3, [r8, #0x670]
 *   0x082e4180  ldrb r3, [r3, #0xc]
 *   0x082e4182  uxtb r2, r2
 *   0x082e4184  ubfx r3, r3, #6, #1
 *   0x082e4188  bfi r2, r3, #4, #1
 *   0x082e418c  movs r3, #0x70
 *   0x082e418e  mla sb, r3, sb, sl
 *   0x082e4192  strb r2, [r4, #4]
 *   0x082e4194  ldr.w r3, [sb, #0x20]
 *   0x082e4198  ldrh r3, [r3, #0xa]
 *   0x082e419a  strh r3, [r4, #0xe]
 *   0x082e419c  ldr.w r1, [r8, #0x6f0]
 *   0x082e41a0  movs r2, #6
 *   0x082e41a2  adds r1, #4
 *   0x082e41a4  b #0x82e4128
 *   0x08309880  push {r0}
 *   0x08309882  ldr r0, [pc, #8]
 *   0x08309884  mov ip, r0
 *   0x08309886  pop {r0}
 *   0x08309888  bx ip
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e4570(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c60(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082e405c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e405c;
L082e405c:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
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
    r8 = 0x04026C30u;
    r4 = r4 + r0;
    r6 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r3 & 0xFFu;
    r3 = 0x00000170u;
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3 + 0x000015C0u;
    r2 = 0x1664u;
    r3 = r3 + r8;
    { uint64_t _s = (uint64_t)(r1) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000000E0u) | ((r2 << 5) & 0x000000E0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r1 = r1 + r8;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e413a;
L082e409e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r5 = 0x00000134u;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r8 + r5;
    r2 = r5 + 0x000002C8u;
    r3 = r4;
    r2 = r2 + r8;
    r0 = r8 + 0x0000000Cu;
    r0 = ext_08309c60(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 716));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 724));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 >> 1) & 0x00000001u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 800));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 717));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = r5 + 0x000002CEu;
    r3 = (r3 & ~0x00000010u) | ((r2 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r1 = r1 + r8;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 717));
    r0 = ext_08309070(r0, r1, r2, r3);
    r3 = 0x1A7Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r3));
    if (r3 == 0) goto L082e412e;
L082e410a:
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e412e;
L082e410e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = 0x14242C4Cu;
    r1 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 + sh_lsl(r1, 1u);
    r1 = r0 + sh_lsl(r1, 4u);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r2;
L082e4128:
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082e412e:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L08309880;
L082e413a:
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r10 = 0x142464E0u;
    r5 = 0x000000F8u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r9, 3u) - r9;
    r0 = r5 * r11 + r8;
    r8 = r5 * r11 + r8;
    r3 = r4;
    r2 = r10 + sh_lsl(r2, 4u);
    r0 = r0 + 0x00000648u;
    r0 = ext_082e4570(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1776));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 45));
    r3 = sh_lsr(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & ~0x0000000Fu) | ((r3 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1766));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1648));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = r2 & 0xFFu;
    r3 = (r3 >> 6) & 0x00000001u;
    r2 = (r2 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    r3 = 0x00000070u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3 * r9 + r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 32));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1776));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L082e4128;
L08309880:
    *(uint32_t *)(_frame + 1020) = r0;
    r0 = 0x0401FC65u;
    r12 = r0;
    r0 = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
