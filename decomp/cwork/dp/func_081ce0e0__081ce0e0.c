/*
 * func_081ce0e0 — S865 CM4 image, flash 0x081CE0E0, 574 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ce0e0  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x081ce0e4  ldr r3, [pc, #0x238]
 *   0x081ce0e6  ldr r5, [pc, #0x23c]
 *   0x081ce0e8  ldrb r6, [r3]
 *   0x081ce0ea  ldr r4, [pc, #0x23c]
 *   0x081ce0ec  sub sp, #0x24
 *   0x081ce0ee  mov r8, r3
 *   0x081ce0f0  cmp r6, #0
 *   0x081ce0f2  beq.w #0x81ce2c0
 *   0x081ce0f6  ldr r3, [pc, #0x234]
 *   0x081ce0f8  ldrb r2, [r3]
 *   0x081ce0fa  cbnz r2, #0x81ce12e
 *   0x081ce0fc  movs r1, #1
 *   0x081ce0fe  strb r1, [r3]
 *   0x081ce100  ldr r3, [pc, #0x22c]
 *   0x081ce102  ldrb r2, [r4]
 *   0x081ce104  ldr r3, [r3]
 *   0x081ce106  str r3, [sp, #0x14]
 *   0x081ce108  ldr r3, [pc, #0x228]
 *   0x081ce10a  ldr r1, [pc, #0x22c]
 *   0x081ce10c  ldr r3, [r3]
 *   0x081ce10e  str r3, [sp, #0x10]
 *   0x081ce110  ldr r3, [pc, #0x228]
 *   0x081ce112  ldr r0, [pc, #0x22c]
 *   0x081ce114  ldr r3, [r3]
 *   0x081ce116  str r3, [sp, #0xc]
 *   0x081ce118  ldr r3, [pc, #0x228]
 *   0x081ce11a  ldr r3, [r3]
 *   0x081ce11c  str r3, [sp, #8]
 *   0x081ce11e  ldr r3, [pc, #0x228]
 *   0x081ce120  ldr r3, [r3]
 *   0x081ce122  strd r2, r3, [sp]
 *   0x081ce126  movs r2, #7
 *   0x081ce128  ldrb r3, [r5]
 *   0x081ce12a  bl #0x8309260
 *   0x081ce12e  ldr r2, [pc, #0x21c]
 *   0x081ce130  ldrb r3, [r5]
 *   0x081ce132  ldr.w r1, [r2, #0x200]
 *   0x081ce136  ldrb r0, [r4]
 *   0x081ce138  ubfx r1, r1, #0x18, #6
 *   0x081ce13c  cmp r1, r3
 *   0x081ce13e  bne #0x81ce14c
 *   0x081ce140  ldr.w r1, [r2, #0x200]
 *   0x081ce144  ubfx r1, r1, #0x10, #5
 *   0x081ce148  cmp r1, r0
 *   0x081ce14a  beq #0x81ce16c
 *   0x081ce14c  ldr.w r1, [r2, #0x200]
 *   0x081ce150  ldr.w r2, [r2, #0x200]
 *   0x081ce154  ubfx r1, r1, #0x18, #6
 *   0x081ce158  ubfx r2, r2, #0x10, #5
 *   0x081ce15c  strd r0, r2, [sp, #4]
 *   0x081ce160  str r1, [sp]
 *   0x081ce162  ldr r0, [pc, #0x1dc]
 *   0x081ce164  ldr r1, [pc, #0x1e8]
 *   0x081ce166  movs r2, #4
 *   0x081ce168  bl #0x8309e10
 *   0x081ce16c  ldr r7, [pc, #0x1e4]
 *   0x081ce16e  ldr r6, [pc, #0x1d0]
 *   0x081ce170  movs r4, #0
 *   0x081ce172  add.w r8, r7, #0x48
 *   0x081ce176  cmp r4, #0xa
 *   0x081ce178  bls #0x81ce192
 *   0x081ce17a  movs r2, #1
 *   0x081ce17c  mov r1, r7
 *   0x081ce17e  mov r0, r6
 *   0x081ce180  mov r3, r4
 *   0x081ce182  bl #0x8309260
 *   0x081ce186  ldr r0, [pc, #0x1d0]
 *   0x081ce188  movw r2, #0xacc
 *   0x081ce18c  mov r1, r8
 *   0x081ce18e  bl #0x8267e20
 *   0x081ce192  ldr r5, [pc, #0x1b8]
 *   0x081ce194  ldr.w r2, [r5, #0x200]
 *   0x081ce198  ands r2, r2, #1
 *   0x081ce19c  beq #0x81ce1f4
 *   0x081ce19e  ldr r3, [pc, #0x1a8]
 *   0x081ce1a0  ldr.w sb, [pc, #0x198]
 *   0x081ce1a4  ldr r2, [r3]
 *   0x081ce1a6  movs r1, #0xf
 *   0x081ce1a8  movs r0, #0
 *   0x081ce1aa  bl #0x830a320
 *   0x081ce1ae  ldr.w r2, [sb]
 *   0x081ce1b2  cmp r2, r0
 *   0x081ce1b4  mov r3, r0
 *   0x081ce1b6  bls #0x81ce224
 *   0x081ce1b8  str r0, [sp, #0x1c]
 *   0x081ce1ba  bl #0x81cd7f0
 *   0x081ce1be  movs r0, #1
 *   0x081ce1c0  bl #0x81cd780
 *   0x081ce1c4  movs r0, #0x14
 *   0x081ce1c6  bl #0x8308fc0
 *   0x081ce1ca  ldr.w r2, [r5, #0x200]
 *   0x081ce1ce  ldr.w r1, [r5, #0x200]
 *   0x081ce1d2  ldr r3, [sp, #0x1c]
 *   0x081ce1d4  ubfx r2, r2, #0x18, #6
 *   0x081ce1d8  ubfx r1, r1, #0x10, #5
 *   0x081ce1dc  strd r2, r1, [sp, #4]
 *   0x081ce1e0  ldr r1, [pc, #0x178]
 *   0x081ce1e2  ldr.w r2, [sb]
 *   0x081ce1e6  str r2, [sp]
 *   0x081ce1e8  movs r2, #4
 *   0x081ce1ea  mov r0, r6
 *   0x081ce1ec  bl #0x8309260
 *   0x081ce1f0  adds r4, #1
 *   0x081ce1f2  b #0x81ce176
 *   0x081ce1f4  ldr r1, [pc, #0x168]
 *   0x081ce1f6  ldr r0, [pc, #0x148]
 *   0x081ce1f8  bl #0x8309e10
 *   0x081ce1fc  cmp r4, #0
 *   0x081ce1fe  beq #0x81ce2a6
 *   0x081ce200  ldr r2, [pc, #0x148]
 *   0x081ce202  ldr r1, [pc, #0x160]
 *   0x081ce204  ldr.w r3, [r2, #0x200]
 *   0x081ce208  ldr.w r2, [r2, #0x200]
 *   0x081ce20c  ldr r0, [pc, #0x130]
 *   0x081ce20e  ubfx r3, r3, #0x18, #6
 *   0x081ce212  ubfx r2, r2, #0x10, #5
 *   0x081ce216  strd r3, r2, [sp]
 *   0x081ce21a  mov r3, r4
 *   0x081ce21c  movs r2, #3
 *   0x081ce21e  bl #0x8309260
 *   0x081ce222  b #0x81ce2a6
 *   0x081ce224  ldr.w sb, [pc, #0x108]
 *   0x081ce228  ldr.w r2, [sb]
 *   0x081ce22c  cmp r0, r2
 *   0x081ce22e  bls #0x81ce264
 *   0x081ce230  str r0, [sp, #0x1c]
 *   0x081ce232  bl #0x81cd7f0
 *   0x081ce236  movs r0, #0
 *   0x081ce238  bl #0x81cd780
 *   0x081ce23c  movs r0, #0x14
 *   0x081ce23e  bl #0x8308fc0
 *   0x081ce242  ldr.w r2, [r5, #0x200]
 *   0x081ce246  ldr.w r1, [r5, #0x200]
 *   0x081ce24a  ldr r3, [sp, #0x1c]
 *   0x081ce24c  ubfx r2, r2, #0x18, #6
 *   0x081ce250  ubfx r1, r1, #0x10, #5
 *   0x081ce254  strd r2, r1, [sp, #4]
 *   0x081ce258  ldr.w r2, [sb]
 *   0x081ce25c  str r2, [sp]
 *   0x081ce25e  ldr r1, [pc, #0x108]
 *   0x081ce260  movs r2, #4
 *   0x081ce262  b #0x81ce1ea
 *   0x081ce264  ldr r1, [pc, #0x104]
 *   0x081ce266  cbz r4, #0x81ce278
 *   0x081ce268  movs r2, #0
 *   0x081ce26a  strb r2, [r1]
 *   0x081ce26c  ldr r0, [pc, #0xd0]
 *   0x081ce26e  ldr r1, [pc, #0x100]
 *   0x081ce270  movs r2, #1
 *   0x081ce272  bl #0x8309260
 *   0x081ce276  b #0x81ce1fc
 *   0x081ce278  ldrb r2, [r1]
 *   0x081ce27a  adds r2, #1
 *   0x081ce27c  uxtb r2, r2
 *   0x081ce27e  cmp r2, #0x14
 *   0x081ce280  bne #0x81ce2bc
 *   0x081ce282  strb r4, [r1]
 *   0x081ce284  ldr.w r2, [r5, #0x200]
 *   0x081ce288  ldr.w r1, [r5, #0x200]
 *   0x081ce28c  ldr r0, [pc, #0xb0]
 *   0x081ce28e  ubfx r2, r2, #0x18, #6
 *   0x081ce292  ubfx r1, r1, #0x10, #5
 *   0x081ce296  strd r2, r1, [sp]
 *   0x081ce29a  ldr r1, [pc, #0xd8]
 *   0x081ce29c  movs r2, #3
 *   0x081ce29e  bl #0x8309260
 *   0x081ce2a2  bl #0x81cd7f0
 *   0x081ce2a6  ldr r0, [pc, #0xd0]
 *   0x081ce2a8  ldr r2, [pc, #0xd0]
 *   0x081ce2aa  ldr r0, [r0]
 *   0x081ce2ac  movs r3, #0
 *   0x081ce2ae  movw r1, #0xbb8
 *   0x081ce2b2  add sp, #0x24
 *   0x081ce2b4  pop.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x081ce2b8  b.w #0x81cd35c
 *   0x081ce2bc  strb r2, [r1]
 *   0x081ce2be  b #0x81ce2a6
 *   0x081ce2c0  ldr r7, [pc, #0x84]
 *   0x081ce2c2  ldr r0, [pc, #0xb4]
 *   0x081ce2c4  mov.w r3, #0x186
 *   0x081ce2c8  str r3, [r7]
 *   0x081ce2ca  ldr r3, [pc, #0x68]
 *   0x081ce2cc  movw r2, #0x1770
 *   0x081ce2d0  str r2, [r3]
 *   0x081ce2d2  ldr r3, [pc, #0x5c]
 *   0x081ce2d4  movw r2, #0x1781
 *   0x081ce2d8  str r2, [r3]
 *   0x081ce2da  ldr r3, [pc, #0x60]
 *   0x081ce2dc  movw r2, #0x175f
 *   0x081ce2e0  str r2, [r3]
 *   0x081ce2e2  bl #0x81cd214
 *   0x081ce2e6  cbz r0, #0x81ce2f2
 *   0x081ce2e8  ldr r1, [pc, #0x94]
 *   0x081ce2ea  ldr r0, [pc, #0x54]
 *   0x081ce2ec  mov r2, r6
 *   0x081ce2ee  bl #0x8309260
 *   0x081ce2f2  ldr r2, [pc, #0x58]
 *   0x081ce2f4  movs r3, #1
 *   0x081ce2f6  strb.w r3, [r8]
 *   0x081ce2fa  ldr.w r3, [r2, #0x200]
 *   0x081ce2fe  ubfx r3, r3, #0x18, #6
 *   0x081ce302  strb r3, [r5]
 *   0x081ce304  ldr.w r3, [r2, #0x200]
 *   0x081ce308  ldr r2, [r7]
 *   0x081ce30a  ubfx r3, r3, #0x10, #5
 *   0x081ce30e  movs r1, #0xf
 *   0x081ce310  movs r0, #0
 *   0x081ce312  strb r3, [r4]
 *   0x081ce314  bl #0x830a320
 *   0x081ce318  ldr r3, [pc, #0x28]
 *   0x081ce31a  str r0, [r3]
 *   0x081ce31c  b #0x81ce2a6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd7f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ce0e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ce0e0;
L081ce0e0:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142094AAu;
    r5 = 0x1420947Eu;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = 0x14209488u;
    r8 = r3;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce2c0;
L081ce0f6:
    r3 = 0x1420947Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L081ce12e;
L081ce0fc:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r3 = 0x14209484u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = 0x14209494u;
    r1 = 0x06002452u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x14209480u;
    r0 = 0x08339318u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x14209478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x14209498u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08309260(r0, r1, r2, r3);
L081ce12e:
    r2 = 0xA2040000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = (r1 >> 24) & 0x0000003Fu;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ce14c;
L081ce140:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r1 = (r1 >> 16) & 0x0000001Fu;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce16c;
L081ce14c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r1 = (r1 >> 24) & 0x0000003Fu;
    r2 = (r2 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r0 = 0x08339318u;
    r1 = 0x060024CFu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L081ce16c:
    r7 = 0x0600251Cu;
    r6 = 0x08339318u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r7 + 0x00000048u;
L081ce176:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ce192;
L081ce17a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r6;
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x06002596u;
    r2 = 0x0ACCu;
    r1 = r8;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ce192:
    r5 = 0xA2040000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce1f4;
L081ce19e:
    r3 = 0x14209498u;
    r9 = 0x14209480u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a320(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    if ((!fC || fZ)) goto L081ce224;
L081ce1b8:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_081cd7f0(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cd780(r0, r1, r2, r3);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308fc0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r1;
    r1 = 0x060025DCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ce1ea:
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081ce176;
L081ce1f4:
    r1 = 0x06002598u;
    r0 = 0x08339318u;
    r0 = ext_08309e10(r0, r1, r2, r3);
L081ce1fc:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce2a6;
L081ce200:
    r2 = 0xA2040000u;
    r1 = 0x06002730u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r0 = 0x08339318u;
    r3 = (r3 >> 24) & 0x0000003Fu;
    r2 = (r2 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r2;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ce2a6;
L081ce224:
    r9 = 0x14209484u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ce264;
L081ce230:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_081cd7f0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cd780(r0, r1, r2, r3);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308fc0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = 0x0600263Bu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ce1ea;
L081ce264:
    r1 = 0x14209490u;
    if (r4 == 0) goto L081ce278;
L081ce268:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r0 = 0x08339318u;
    r1 = 0x0600269Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ce1fc;
L081ce278:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ce2bc;
L081ce282:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r0 = 0x08339318u;
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r1;
    r1 = 0x060026D9u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081cd7f0(r0, r1, r2, r3);
L081ce2a6:
    r0 = 0x1420948Cu;
    r2 = 0x081CD7EDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0BB8u;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081ce2bc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    goto L081ce2a6;
L081ce2c0:
    r7 = 0x14209498u;
    r0 = 0x1420948Cu;
    r3 = 0x00000186u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = 0x14209494u;
    r2 = 0x1770u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14209484u;
    r2 = 0x1781u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14209480u;
    r2 = 0x175Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_081cd214(r0, r1, r2, r3);
    if (r0 == 0) goto L081ce2f2;
L081ce2e8:
    r1 = 0x0600277Eu;
    r0 = 0x08339318u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ce2f2:
    r2 = 0xA2040000u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r3 = (r3 >> 24) & 0x0000003Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 >> 16) & 0x0000001Fu;
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_0830a320(r0, r1, r2, r3);
    r3 = 0x14209478u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L081ce2a6;
    return r0;
}
