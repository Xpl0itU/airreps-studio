/*
 * func_08200e04 — S865 CM4 image, flash 0x08200E04, 576 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08200e04  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08200e08  vpush {d8}
 *   0x08200e0c  mov sl, r3
 *   0x08200e0e  ldr r3, [r1]
 *   0x08200e10  ldr r5, [pc, #0x230]
 *   0x08200e12  sub sp, #0x3c
 *   0x08200e14  strd r2, r3, [sp, #4]
 *   0x08200e18  ldr r3, [r5]
 *   0x08200e1a  ldrb r3, [r3]
 *   0x08200e1c  str r3, [sp]
 *   0x08200e1e  mov r4, r0
 *   0x08200e20  mov r3, r0
 *   0x08200e22  mov r8, r1
 *   0x08200e24  ldr r0, [pc, #0x220]
 *   0x08200e26  ldr r1, [pc, #0x224]
 *   0x08200e28  mov r7, r2
 *   0x08200e2a  movs r2, #4
 *   0x08200e2c  bl #0x8309260
 *   0x08200e30  ldr r3, [r5]
 *   0x08200e32  ldrb r3, [r3]
 *   0x08200e34  cmp r3, r4
 *   0x08200e36  blo.w #0x8201040
 *   0x08200e3a  movs r0, #2
 *   0x08200e3c  bl #0x822002c
 *   0x08200e40  cmp r0, #2
 *   0x08200e42  ldr r6, [pc, #0x20c]
 *   0x08200e44  str r0, [sp, #0x14]
 *   0x08200e46  mov.w sb, #0
 *   0x08200e4a  beq #0x8200e52
 *   0x08200e4c  ldr r3, [r6]
 *   0x08200e4e  strb r4, [r3]
 *   0x08200e50  b #0x8200ebe
 *   0x08200e52  bl #0x821e998
 *   0x08200e56  strd sb, sb, [sp, #0x2c]
 *   0x08200e5a  vmov s16, r0
 *   0x08200e5e  str.w sb, [sp, #0x34]
 *   0x08200e62  str.w sb, [sp, #0x1c]
 *   0x08200e66  strh.w sb, [sp, #0x20]
 *   0x08200e6a  bl #0x8221b84
 *   0x08200e6e  cmp r0, #0x20
 *   0x08200e70  mov fp, r0
 *   0x08200e72  beq #0x8200e4c
 *   0x08200e74  ldr r1, [r6]
 *   0x08200e76  ldrb r0, [r1]
 *   0x08200e78  cmp r0, r4
 *   0x08200e7a  bls.w #0x8200fc4
 *   0x08200e7e  mov r2, sb
 *   0x08200e80  mov r1, sb
 *   0x08200e82  mov.w r0, #-1
 *   0x08200e86  bl #0x81ff740
 *   0x08200e8a  mov r2, sb
 *   0x08200e8c  mov sl, r0
 *   0x08200e8e  mov r1, sb
 *   0x08200e90  mvn r0, #0x100
 *   0x08200e94  bl #0x81ff2dc
 *   0x08200e98  sub.w r3, fp, #0x40
 *   0x08200e9c  rsbs.w fp, r3, #0
 *   0x08200ea0  adc.w fp, fp, r3
 *   0x08200ea4  ldr r3, [r5]
 *   0x08200ea6  ldrb r3, [r3, #1]
 *   0x08200ea8  add r3, fp
 *   0x08200eaa  add sl, r3
 *   0x08200eac  add r0, sl
 *   0x08200eae  cmp r0, r4
 *   0x08200eb0  bhi #0x8200eca
 *   0x08200eb2  ldr r3, [r6]
 *   0x08200eb4  movs r1, #1
 *   0x08200eb6  strb r4, [r3]
 *   0x08200eb8  movs r0, #0xff
 *   0x08200eba  bl #0x81ff830
 *   0x08200ebe  movs r0, #0
 *   0x08200ec0  add sp, #0x3c
 *   0x08200ec2  vpop {d8}
 *   0x08200ec6  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08200eca  mov r2, sb
 *   0x08200ecc  mov r1, sb
 *   0x08200ece  mov.w r0, #-1
 *   0x08200ed2  bl #0x81ff740
 *   0x08200ed6  mov r2, sb
 *   0x08200ed8  mov sl, r0
 *   0x08200eda  mov r1, sb
 *   0x08200edc  mvn r0, #0x100
 *   0x08200ee0  bl #0x81ff2dc
 *   0x08200ee4  ldr r3, [r5]
 *   0x08200ee6  ldrb r3, [r3, #1]
 *   0x08200ee8  subs r3, r3, r4
 *   0x08200eea  add r3, fp
 *   0x08200eec  add sl, r3
 *   0x08200eee  add.w r3, sl, r0
 *   0x08200ef2  str r3, [sp, #0x10]
 *   0x08200ef4  cmp r7, #0
 *   0x08200ef6  bne #0x8200fbc
 *   0x08200ef8  mov r2, r7
 *   0x08200efa  add r1, sp, #0x1c
 *   0x08200efc  mvn r0, #0x100
 *   0x08200f00  bl #0x81ff740
 *   0x08200f04  cbz r0, #0x8200f3a
 *   0x08200f06  add r0, sp, #0x1c
 *   0x08200f08  bl #0x81ff6d4
 *   0x08200f0c  ldr.w sb, [sp, #0x14]
 *   0x08200f10  mov.w r7, #-1
 *   0x08200f14  b #0x8200f32
 *   0x08200f16  movs r0, #1
 *   0x08200f18  bl #0x821f59c
 *   0x08200f1c  movs r2, #6
 *   0x08200f1e  mov r1, r0
 *   0x08200f20  add r0, sp, #0x2c
 *   0x08200f22  bl #0x820c1e6
 *   0x08200f26  add r0, sp, #0x2c
 *   0x08200f28  str r7, [sp, #0x34]
 *   0x08200f2a  bl #0x81ff3cc
 *   0x08200f2e  add.w sb, sb, #1
 *   0x08200f32  ldr r3, [sp, #0x10]
 *   0x08200f34  cmp sb, r3
 *   0x08200f36  bls #0x8200f16
 *   0x08200f38  b #0x8200eb2
 *   0x08200f3a  mov.w sb, #1
 *   0x08200f3e  b #0x8200f10
 *   0x08200f40  movs r3, #0x34
 *   0x08200f42  mul r3, r3, sl
 *   0x08200f46  adds r2, r1, r3
 *   0x08200f48  ldrb.w r2, [r2, #0xbe]
 *   0x08200f4c  cmp r2, #2
 *   0x08200f4e  bls #0x8200f9c
 *   0x08200f50  add.w r5, r3, #0xb8
 *   0x08200f54  movs r2, #6
 *   0x08200f56  add r1, r5
 *   0x08200f58  mov r0, r8
 *   0x08200f5a  bl #0x820c214
 *   0x08200f5e  cbz r0, #0x8200f9c
 *   0x08200f60  ldr r1, [r6]
 *   0x08200f62  vmov r0, s16
 *   0x08200f66  movs r2, #6
 *   0x08200f68  add r1, r5
 *   0x08200f6a  bl #0x820c214
 *   0x08200f6e  cbz r0, #0x8200f9c
 *   0x08200f70  ldr r1, [r6]
 *   0x08200f72  mov.w r2, #-1
 *   0x08200f76  str r2, [sp, #0x34]
 *   0x08200f78  add r1, r5
 *   0x08200f7a  movs r2, #6
 *   0x08200f7c  add r0, sp, #0x2c
 *   0x08200f7e  bl #0x820c1e6
 *   0x08200f82  ldr r1, [pc, #0xd0]
 *   0x08200f84  ldr r0, [pc, #0xc0]
 *   0x08200f86  movs r2, #0
 *   0x08200f88  bl #0x8309260
 *   0x08200f8c  add r0, sp, #0x2c
 *   0x08200f8e  bl #0x81ff3cc
 *   0x08200f92  ldr r3, [sp, #0x10]
 *   0x08200f94  add.w fp, fp, #1
 *   0x08200f98  cmp r3, fp
 *   0x08200f9a  beq #0x8200fa8
 *   0x08200f9c  add.w sl, sl, #1
 *   0x08200fa0  ldr r1, [r6]
 *   0x08200fa2  ldrb r3, [r1]
 *   0x08200fa4  cmp r3, sl
 *   0x08200fa6  bhi #0x8200f40
 *   0x08200fa8  add.w sb, sb, #1
 *   0x08200fac  add.w r8, r8, #6
 *   0x08200fb0  cmp sb, r7
 *   0x08200fb2  bhi.w #0x8200eb2
 *   0x08200fb6  mov.w sl, #0
 *   0x08200fba  b #0x8200fa0
 *   0x08200fbc  mov.w sb, #1
 *   0x08200fc0  mov fp, sb
 *   0x08200fc2  b #0x8200fb0
 *   0x08200fc4  bhs.w #0x8200ebe
 *   0x08200fc8  strb r4, [r1]
 *   0x08200fca  movs r0, #0xff
 *   0x08200fcc  movs r1, #1
 *   0x08200fce  bl #0x81ff830
 *   0x08200fd2  cmp.w sl, #0
 *   0x08200fd6  beq.w #0x8200ebe
 *   0x08200fda  movs r2, #1
 *   0x08200fdc  add r1, sp, #0x24
 *   0x08200fde  mvn r0, #0x100
 *   0x08200fe2  bl #0x81ff2dc
 *   0x08200fe6  movs r4, #1
 *   0x08200fe8  cmp r4, #3
 *   0x08200fea  beq.w #0x8200ebe
 *   0x08200fee  mov r0, r4
 *   0x08200ff0  bl #0x821f59c
 *   0x08200ff4  cmp r0, #0
 *   0x08200ff6  beq.w #0x8200ebe
 *   0x08200ffa  mov r0, r4
 *   0x08200ffc  bl #0x821f59c
 *   0x08201000  movs r2, #6
 *   0x08201002  mov r1, r0
 *   0x08201004  add r0, sp, #0x24
 *   0x08201006  bl #0x820c214
 *   0x0820100a  cbz r0, #0x820103c
 *   0x0820100c  mov r0, r4
 *   0x0820100e  bl #0x821f59c
 *   0x08201012  movs r2, #6
 *   0x08201014  mov r1, r0
 *   0x08201016  add r0, sp, #0x2c
 *   0x08201018  bl #0x820c1e6
 *   0x0820101c  ldr r3, [pc, #0x24]
 *   0x0820101e  ldr r1, [pc, #0x38]
 *   0x08201020  ldr r3, [r3]
 *   0x08201022  ldr r0, [pc, #0x24]
 *   0x08201024  ldr r3, [r3, #8]
 *   0x08201026  bic r3, r3, #0x100
 *   0x0820102a  str r3, [sp, #0x34]
 *   0x0820102c  movs r2, #1
 *   0x0820102e  ldr r3, [sp, #0x24]
 *   0x08201030  bl #0x8309260
 *   0x08201034  add r0, sp, #0x2c
 *   0x08201036  bl #0x81ff8f0
 *   0x0820103a  b #0x8200ebe
 *   0x0820103c  adds r4, #1
 *   0x0820103e  b #0x8200fe8
 *   0x08201040  ldr r0, [pc, #0x18]
 *   0x08201042  b #0x8200ec0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff6d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08200e04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08200e04;
L08200e04:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r10 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r5 = 0x14231F4Cu;
    *(volatile uint32_t *)((_frame + 924)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 924)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r4 = r0;
    r3 = r0;
    r8 = r1;
    r0 = 0x08338C50u;
    r1 = 0x06060FA8u;
    r7 = r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08201040;
L08200e3a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x14231F50u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r9 = 0x00000000u;
    if (fZ) goto L08200e52;
L08200e4c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    goto L08200ebe;
L08200e52:
    r0 = ext_0821e998(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r9;
    s16 = r0;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r9;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r9;
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r9;
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r0;
    if (fZ) goto L08200e4c;
L08200e74:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200fc4;
L08200e7e:
    r2 = r9;
    r1 = r9;
    r0 = 0xFFFFFFFFu;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r2 = r9;
    r10 = r0;
    r1 = r9;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r3 = r11 - 0x00000040u;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = _res;
    { uint64_t _s = (uint64_t)(r11) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r11) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = r3 + r11;
    r10 = r10 + r3;
    r0 = r0 + r10;
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200eca;
L08200eb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
L08200ebe:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08200ec0:
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08200eca:
    r2 = r9;
    r1 = r9;
    r0 = 0xFFFFFFFFu;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r2 = r9;
    r10 = r0;
    r1 = r9;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r11;
    r10 = r10 + r3;
    r3 = r10 + r0;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200fbc;
L08200ef8:
    r2 = r7;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff740(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f3a;
L08200f06:
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    r9 = *(volatile uint32_t *)((_frame + 940));
L08200f10:
    r7 = 0xFFFFFFFFu;
    goto L08200f32;
L08200f16:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
L08200f32:
    r3 = *(volatile uint32_t *)((_frame + 936));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200f16;
L08200f38:
    goto L08200eb2;
L08200f3a:
    r9 = 0x00000001u;
    goto L08200f10;
L08200f40:
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r10;
    { uint64_t _s = (uint64_t)(r1) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 190));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200f9c;
L08200f50:
    r5 = r3 + 0x000000B8u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r5;
    r0 = r8;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f9c;
L08200f60:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = s16;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f9c;
L08200f70:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r1 = r1 + r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = 0x06061023u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r11 = r11 + 0x00000001u;
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200fa8;
L08200f9c:
    r10 = r10 + 0x00000001u;
L08200fa0:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200f40;
L08200fa8:
    r9 = r9 + 0x00000001u;
    r8 = r8 + 0x00000006u;
L08200fb0:
    { int64_t _d = (int64_t)(r9) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r7)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200eb2;
L08200fb6:
    r10 = 0x00000000u;
    goto L08200fa0;
L08200fbc:
    r9 = 0x00000001u;
    r11 = r9;
    goto L08200fb0;
L08200fc4:
    if (fC) goto L08200ebe;
L08200fc8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r4;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200fda:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000024u;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08200fe8:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200fee:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200ffa:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000024u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L0820103c;
L0820100c:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r1 = 0x0606107Bu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08338C50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    goto L08200ebe;
L0820103c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08200fe8;
L08201040:
    r0 = 0x03FFFFF1u;
    goto L08200ec0;
    return r0;
}
