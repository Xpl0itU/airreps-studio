/*
 * func_0826b1f0 — S865 CM4 image, flash 0x0826B1F0, 578 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826b1f0  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0826b1f4  ldr r3, [pc, #0x23c]
 *   0x0826b1f6  sub sp, #0xc0
 *   0x0826b1f8  ldrb r3, [r3, r0]
 *   0x0826b1fa  str r1, [sp, #4]
 *   0x0826b1fc  mov r5, r0
 *   0x0826b1fe  cmp r3, #0
 *   0x0826b200  beq.w #0x826b422
 *   0x0826b204  bl #0x826ae26
 *   0x0826b208  cmp r0, #0
 *   0x0826b20a  beq.w #0x826b426
 *   0x0826b20e  cmp r5, #2
 *   0x0826b210  bhi.w #0x826b42a
 *   0x0826b214  ldr r3, [pc, #0x220]
 *   0x0826b216  ldrb r2, [r3, r5]
 *   0x0826b218  mov r8, r3
 *   0x0826b21a  cmp r2, #0
 *   0x0826b21c  beq.w #0x826b42e
 *   0x0826b220  ldr.w sb, [pc, #0x228]
 *   0x0826b224  ldr r7, [pc, #0x214]
 *   0x0826b226  movs r6, #0x1c
 *   0x0826b228  mla r6, r6, r5, sb
 *   0x0826b22c  ldr.w r2, [r7, r5, lsl #2]
 *   0x0826b230  ldr r3, [r6, #0x14]
 *   0x0826b232  udiv r4, r2, r3
 *   0x0826b236  mls r4, r3, r4, r2
 *   0x0826b23a  ldr r3, [r6, #8]
 *   0x0826b23c  ldr r2, [r6, #0x10]
 *   0x0826b23e  mov.w sl, #1
 *   0x0826b242  mla r4, r2, r4, r3
 *   0x0826b246  add.w r1, sp, #0xf
 *   0x0826b24a  mov r2, sl
 *   0x0826b24c  add.w r0, r4, #8
 *   0x0826b250  strb.w sl, [sp, #0xf]
 *   0x0826b254  bl #0x81e5472
 *   0x0826b258  mov r2, sl
 *   0x0826b25a  mov r1, r6
 *   0x0826b25c  add.w r0, r4, #9
 *   0x0826b260  bl #0x81e5472
 *   0x0826b264  movs r2, #0x20
 *   0x0826b266  movs r1, #0
 *   0x0826b268  add r0, sp, #0x30
 *   0x0826b26a  bl #0x82665c0
 *   0x0826b26e  ldr r0, [r6, #4]
 *   0x0826b270  bl #0x81cb184
 *   0x0826b274  cmp r0, #0x20
 *   0x0826b276  bhi.w #0x826b41e
 *   0x0826b27a  ldr r0, [r6, #4]
 *   0x0826b27c  bl #0x81cb184
 *   0x0826b280  mov r2, r0
 *   0x0826b282  movs r6, #0x1c
 *   0x0826b284  mla r6, r6, r5, sb
 *   0x0826b288  add r0, sp, #0x30
 *   0x0826b28a  ldr r1, [r6, #4]
 *   0x0826b28c  bl #0x8306458
 *   0x0826b290  movs r2, #0x20
 *   0x0826b292  add r1, sp, #0x30
 *   0x0826b294  add.w r0, r4, #0xc
 *   0x0826b298  bl #0x81e5472
 *   0x0826b29c  ldr r3, [r6, #0x10]
 *   0x0826b29e  movs r2, #4
 *   0x0826b2a0  subs r3, #0xe4
 *   0x0826b2a2  add r1, sp, #0x18
 *   0x0826b2a4  add.w r0, r4, #0x2c
 *   0x0826b2a8  str r3, [sp, #0x18]
 *   0x0826b2aa  bl #0x81e5472
 *   0x0826b2ae  movs r2, #4
 *   0x0826b2b0  add.w r1, sp, r2
 *   0x0826b2b4  add.w r0, r4, #0x30
 *   0x0826b2b8  bl #0x81e5472
 *   0x0826b2bc  ldr.w r3, [r7, r5, lsl #2]
 *   0x0826b2c0  str r3, [sp, #0x14]
 *   0x0826b2c2  adds r2, r3, #1
 *   0x0826b2c4  str.w r2, [r7, r5, lsl #2]
 *   0x0826b2c8  add r1, sp, #0x14
 *   0x0826b2ca  movs r2, #4
 *   0x0826b2cc  add.w r0, r4, #0x34
 *   0x0826b2d0  bl #0x81e5472
 *   0x0826b2d4  movs r2, #0x20
 *   0x0826b2d6  movs r1, #0
 *   0x0826b2d8  add r0, sp, #0x30
 *   0x0826b2da  bl #0x82665c0
 *   0x0826b2de  movs r3, #0
 *   0x0826b2e0  add r0, sp, #0x24
 *   0x0826b2e2  strb.w r3, [sp, #0xe]
 *   0x0826b2e6  bl #0x81e53fc
 *   0x0826b2ea  cbz r0, #0x826b31e
 *   0x0826b2ec  ldrb.w r3, [sp, #0x2c]
 *   0x0826b2f0  strb.w r3, [sp, #0x30]
 *   0x0826b2f4  ldrb.w r3, [sp, #0x2a]
 *   0x0826b2f8  strb.w r3, [sp, #0x31]
 *   0x0826b2fc  ldrh.w r3, [sp, #0x28]
 *   0x0826b300  rev16 r3, r3
 *   0x0826b302  strh.w r3, [sp, #0x32]
 *   0x0826b306  ldrh.w r3, [sp, #0x26]
 *   0x0826b30a  rev16 r3, r3
 *   0x0826b30c  strh.w r3, [sp, #0x34]
 *   0x0826b310  ldrh.w r3, [sp, #0x24]
 *   0x0826b314  strh.w r3, [sp, #0x36]
 *   0x0826b318  movs r3, #1
 *   0x0826b31a  strb.w r3, [sp, #0xe]
 *   0x0826b31e  movs r2, #8
 *   0x0826b320  add r1, sp, #0x30
 *   0x0826b322  add.w r0, r4, #0x38
 *   0x0826b326  bl #0x81e5472
 *   0x0826b32a  movs r2, #1
 *   0x0826b32c  add.w r1, sp, #0xe
 *   0x0826b330  adds r0, r4, r2
 *   0x0826b332  bl #0x81e5472
 *   0x0826b336  bl #0x81e5448
 *   0x0826b33a  movs r6, #1
 *   0x0826b33c  str r0, [sp, #0x10]
 *   0x0826b33e  movs r2, #4
 *   0x0826b340  add r1, sp, #0x10
 *   0x0826b342  add.w r0, r4, #0xe0
 *   0x0826b346  bl #0x81e5472
 *   0x0826b34a  mov r2, r6
 *   0x0826b34c  add r1, sp, #0x1c
 *   0x0826b34e  add.w r0, r4, #0xa
 *   0x0826b352  str r6, [sp, #0x1c]
 *   0x0826b354  bl #0x81e5472
 *   0x0826b358  mov r2, r6
 *   0x0826b35a  add r1, sp, #0x20
 *   0x0826b35c  add.w r0, r4, #0xb
 *   0x0826b360  str r6, [sp, #0x20]
 *   0x0826b362  bl #0x81e5472
 *   0x0826b366  movs r2, #0x30
 *   0x0826b368  movs r1, #0
 *   0x0826b36a  add r0, sp, #0x50
 *   0x0826b36c  bl #0x82665c0
 *   0x0826b370  ldr r0, [pc, #0xcc]
 *   0x0826b372  bl #0x81cb184
 *   0x0826b376  cmp r0, #0x30
 *   0x0826b378  mov r2, r0
 *   0x0826b37a  ldr r1, [pc, #0xc4]
 *   0x0826b37c  it hs
 *   0x0826b37e  movs r2, #0x30
 *   0x0826b380  add r0, sp, #0x50
 *   0x0826b382  bl #0x8309de0
 *   0x0826b386  movs r2, #0x30
 *   0x0826b388  add r1, sp, #0x50
 *   0x0826b38a  add.w r0, r4, #0x40
 *   0x0826b38e  bl #0x81e5472
 *   0x0826b392  movs r2, #0x30
 *   0x0826b394  movs r1, #0
 *   0x0826b396  add r0, sp, #0x50
 *   0x0826b398  bl #0x82665c0
 *   0x0826b39c  ldr r0, [pc, #0xa4]
 *   0x0826b39e  bl #0x81cb184
 *   0x0826b3a2  cmp r0, #0x30
 *   0x0826b3a4  mov r2, r0
 *   0x0826b3a6  ldr r1, [pc, #0x9c]
 *   0x0826b3a8  it hs
 *   0x0826b3aa  movs r2, #0x30
 *   0x0826b3ac  add r0, sp, #0x50
 *   0x0826b3ae  bl #0x8309de0
 *   0x0826b3b2  movs r2, #0x30
 *   0x0826b3b4  add r1, sp, #0x50
 *   0x0826b3b6  add.w r0, r4, #0x70
 *   0x0826b3ba  bl #0x81e5472
 *   0x0826b3be  ldr r1, [pc, #0x88]
 *   0x0826b3c0  movs r2, #0x40
 *   0x0826b3c2  add r0, sp, #0x80
 *   0x0826b3c4  bl #0x8309de0
 *   0x0826b3c8  adds r7, r4, #6
 *   0x0826b3ca  movs r2, #0x40
 *   0x0826b3cc  add r1, sp, #0x80
 *   0x0826b3ce  add.w r0, r4, #0xa0
 *   0x0826b3d2  bl #0x81e5472
 *   0x0826b3d6  movs r3, #0xe4
 *   0x0826b3d8  movs r2, #2
 *   0x0826b3da  add r1, sp, #0x50
 *   0x0826b3dc  mov r0, r7
 *   0x0826b3de  strh.w r3, [sp, #0x50]
 *   0x0826b3e2  bl #0x81e5472
 *   0x0826b3e6  ldrh.w r1, [sp, #0x50]
 *   0x0826b3ea  mov r0, r7
 *   0x0826b3ec  subs r1, #6
 *   0x0826b3ee  bl #0x826adee
 *   0x0826b3f2  movs r2, #2
 *   0x0826b3f4  strh.w r0, [sp, #0x80]
 *   0x0826b3f8  add r1, sp, #0x80
 *   0x0826b3fa  adds r0, r4, #4
 *   0x0826b3fc  bl #0x81e5472
 *   0x0826b400  movs r3, #0xfc
 *   0x0826b402  mov r2, r6
 *   0x0826b404  add.w r1, sp, #0xe
 *   0x0826b408  mov r0, r4
 *   0x0826b40a  strb.w r3, [sp, #0xe]
 *   0x0826b40e  bl #0x81e5472
 *   0x0826b412  movs r0, #0
 *   0x0826b414  strb.w r0, [r8, r5]
 *   0x0826b418  add sp, #0xc0
 *   0x0826b41a  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0826b41e  movs r2, #0x20
 *   0x0826b420  b #0x826b282
 *   0x0826b422  movs r0, #3
 *   0x0826b424  b #0x826b418
 *   0x0826b426  movs r0, #4
 *   0x0826b428  b #0x826b418
 *   0x0826b42a  movs r0, #2
 *   0x0826b42c  b #0x826b418
 *   0x0826b42e  movs r0, #5
 *   0x0826b430  b #0x826b418
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e53fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5472(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826adee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ae26(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826b1f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826b1f0;
L0826b1f0:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142413E8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r0));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r1;
    r5 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826b422;
L0826b204:
    r0 = ext_0826ae26(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826b426;
L0826b20e:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826b42a;
L0826b214:
    r3 = 0x142413EBu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r8 = r3;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826b42e;
L0826b220:
    r9 = 0x14241394u;
    r7 = 0x14241388u;
    r6 = 0x0000001Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r5 + r9;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r5 << 2)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r4 = r3 ? (r2 / r3) : 0;
    r4 = r2 - r3 * r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r10 = 0x00000001u;
    r4 = r2 * r4 + r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x0000000Fu;
    r2 = r10;
    r0 = r4 + 0x00000008u;
    *(volatile uint8_t *)((_frame + 815)) = (uint8_t)r10;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = r10;
    r1 = r6;
    r0 = r4 + 0x00000009u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000030u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826b41e;
L0826b27a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = r0;
L0826b282:
    r6 = 0x0000001Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r5 + r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000030u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_08306458(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000030u;
    r0 = r4 + 0x0000000Cu;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x000000E4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000E4u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000018u;
    r0 = r4 + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + r2;
    r0 = r4 + 0x00000030u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r5 << 2)));
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r5 << 2))) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000014u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000034u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000030u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000024u;
    *(volatile uint8_t *)((_frame + 814)) = (uint8_t)r3;
    r0 = ext_081e53fc(r0, r1, r2, r3);
    if (r0 == 0) goto L0826b31e;
L0826b2ec:
    r3 = *(volatile uint8_t *)((_frame + 844));
    *(volatile uint8_t *)((_frame + 848)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 842));
    *(volatile uint8_t *)((_frame + 849)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 840));
    r3 = ((r3 >> 8) & 0x00FF00FFu) | ((r3 << 8) & 0xFF00FF00u);
    *(volatile uint16_t *)((_frame + 850)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 838));
    r3 = ((r3 >> 8) & 0x00FF00FFu) | ((r3 << 8) & 0xFF00FF00u);
    *(volatile uint16_t *)((_frame + 852)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 836));
    *(volatile uint16_t *)((_frame + 854)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 814)) = (uint8_t)r3;
L0826b31e:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000030u;
    r0 = r4 + 0x00000038u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x0000000Eu;
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r0 = ext_081e5448(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000010u;
    r0 = r4 + 0x000000E0u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x0000001Cu;
    r0 = r4 + 0x0000000Au;
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r6;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000020u;
    r0 = r4 + 0x0000000Bu;
    *(volatile uint32_t *)((_frame + 832)) = (uint32_t)r6;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x14208D62u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000030u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r1 = 0x14208D62u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = 0x00000030u;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = r4 + 0x00000040u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x14208D38u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000030u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r1 = 0x14208D38u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = 0x00000030u;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = r4 + 0x00000070u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r1 = 0x14241348u;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000080u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000080u;
    r0 = r4 + 0x000000A0u;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r3 = 0x000000E4u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000050u;
    r0 = r7;
    *(volatile uint16_t *)((_frame + 880)) = (uint16_t)r3;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)((_frame + 880));
    r0 = r7;
    { int64_t _d = (int64_t)(r1) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000006u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_0826adee(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x00000080u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 800) + 0x0000000Eu;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 814)) = (uint8_t)r3;
    r0 = ext_081e5472(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r5)) = (uint8_t)r0;
L0826b418:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826b41e:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826b282;
L0826b422:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826b418;
L0826b426:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826b418;
L0826b42a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826b418;
L0826b42e:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826b418;
    return r0;
}
