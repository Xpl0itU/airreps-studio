/*
 * func_0827caa4 — S865 CM4 image, flash 0x0827CAA4, 282 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827caa4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0827caa8  mov r6, r0
 *   0x0827caaa  ldr r0, [r0, #8]
 *   0x0827caac  cbnz r0, #0x827caba
 *   0x0827caae  ldr r2, [pc, #0x110]
 *   0x0827cab0  movs r3, #0x9d
 *   0x0827cab2  add.w r1, r2, #0x4e
 *   0x0827cab6  bl #0x81fc7fc
 *   0x0827caba  ldr r0, [r6, #0xc]
 *   0x0827cabc  cbnz r0, #0x827caca
 *   0x0827cabe  ldr r2, [pc, #0x104]
 *   0x0827cac0  movs r3, #0x9e
 *   0x0827cac2  add.w r1, r2, #0x4e
 *   0x0827cac6  bl #0x81fc7fc
 *   0x0827caca  ldr r0, [r6]
 *   0x0827cacc  cbnz r0, #0x827cada
 *   0x0827cace  ldr r2, [pc, #0xf8]
 *   0x0827cad0  movs r3, #0x9f
 *   0x0827cad2  add.w r1, r2, #0x4e
 *   0x0827cad6  bl #0x81fc7fc
 *   0x0827cada  ldrh r0, [r6, #4]
 *   0x0827cadc  bl #0x827a574
 *   0x0827cae0  mov r4, r0
 *   0x0827cae2  cbnz r0, #0x827cb1e
 *   0x0827cae4  ldrd r5, r7, [r6, #8]
 *   0x0827cae8  ldrh r2, [r6, #4]
 *   0x0827caea  ldr r1, [r6]
 *   0x0827caec  mov r0, r5
 *   0x0827caee  bl #0x827a784
 *   0x0827caf2  cbz r0, #0x827cb02
 *   0x0827caf4  ldr r2, [pc, #0xd4]
 *   0x0827caf6  movs r3, #0xa9
 *   0x0827caf8  add.w r1, r2, #0x4e
 *   0x0827cafc  mov r0, r4
 *   0x0827cafe  bl #0x81fc7fc
 *   0x0827cb02  ldrh r3, [r7]
 *   0x0827cb04  strh r3, [r5, #0x14]
 *   0x0827cb06  ldrh r3, [r7, #2]
 *   0x0827cb08  strh r3, [r5, #0x16]
 *   0x0827cb0a  ldrh r3, [r7, #4]
 *   0x0827cb0c  strh r3, [r5, #0x18]
 *   0x0827cb0e  ldrh r3, [r7, #6]
 *   0x0827cb10  strh r3, [r5, #0x1a]
 *   0x0827cb12  ldrb r3, [r7, #8]
 *   0x0827cb14  strb r3, [r5, #0x1e]
 *   0x0827cb16  ldrb r3, [r7, #9]
 *   0x0827cb18  strb r3, [r5, #0x1f]
 *   0x0827cb1a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0827cb1e  subs r4, r0, #1
 *   0x0827cb20  uxtb r4, r4
 *   0x0827cb22  cmp r4, #1
 *   0x0827cb24  bhi #0x827cbac
 *   0x0827cb26  ldrd r4, r5, [r6, #8]
 *   0x0827cb2a  ldrh r2, [r6, #4]
 *   0x0827cb2c  ldr r1, [r6]
 *   0x0827cb2e  mov r0, r4
 *   0x0827cb30  bl #0x827a784
 *   0x0827cb34  cbz r0, #0x827cb44
 *   0x0827cb36  ldr r2, [pc, #0x98]
 *   0x0827cb38  movs r3, #0xb9
 *   0x0827cb3a  add.w r1, r2, #0x4e
 *   0x0827cb3e  movs r0, #0
 *   0x0827cb40  bl #0x81fc7fc
 *   0x0827cb44  ldrh r3, [r5]
 *   0x0827cb46  strh r3, [r4, #0x14]
 *   0x0827cb48  ldrh r3, [r5, #2]
 *   0x0827cb4a  strh r3, [r4, #0x16]
 *   0x0827cb4c  ldrh r3, [r5, #4]
 *   0x0827cb4e  strh r3, [r4, #0x18]
 *   0x0827cb50  ldrh r3, [r5, #6]
 *   0x0827cb52  strh r3, [r4, #0x1a]
 *   0x0827cb54  ldrb r3, [r5, #8]
 *   0x0827cb56  strb r3, [r4, #0x1e]
 *   0x0827cb58  ldrb r3, [r5, #9]
 *   0x0827cb5a  strb r3, [r4, #0x1f]
 *   0x0827cb5c  ldrh r3, [r5, #0xa]
 *   0x0827cb5e  strh.w r3, [r4, #0x42]
 *   0x0827cb62  ldrh r3, [r5, #0xc]
 *   0x0827cb64  strh.w r3, [r4, #0x44]
 *   0x0827cb68  ldrh r3, [r5, #0xe]
 *   0x0827cb6a  strh.w r3, [r4, #0x46]
 *   0x0827cb6e  ldrh r3, [r5, #0x10]
 *   0x0827cb70  strh.w r3, [r4, #0x48]
 *   0x0827cb74  ldrb r3, [r5, #0x12]
 *   0x0827cb76  strb.w r3, [r4, #0x4a]
 *   0x0827cb7a  ldrb r3, [r5, #0x13]
 *   0x0827cb7c  strb.w r3, [r4, #0x4b]
 *   0x0827cb80  ldrb r3, [r5, #0x14]
 *   0x0827cb82  strb.w r3, [r4, #0x4c]
 *   0x0827cb86  ldrb r3, [r5, #0x15]
 *   0x0827cb88  strb.w r3, [r4, #0x4e]
 *   0x0827cb8c  ldrb r3, [r5, #0x16]
 *   0x0827cb8e  strb.w r3, [r4, #0x4f]
 *   0x0827cb92  ldrb r3, [r5, #0x17]
 *   0x0827cb94  strb.w r3, [r4, #0x50]
 *   0x0827cb98  ldrb r3, [r5, #0x18]
 *   0x0827cb9a  strb.w r3, [r4, #0x51]
 *   0x0827cb9e  ldrb r3, [r5, #0x19]
 *   0x0827cba0  strb.w r3, [r4, #0x52]
 *   0x0827cba4  ldrb r3, [r5, #0x1a]
 *   0x0827cba6  strb.w r3, [r4, #0x53]
 *   0x0827cbaa  b #0x827cb1a
 *   0x0827cbac  ldr r2, [pc, #0x24]
 *   0x0827cbae  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0827cbb2  movs r3, #0xd3
 *   0x0827cbb4  add.w r1, r2, #0x4e
 *   0x0827cbb8  movs r0, #0
 *   0x0827cbba  b.w #0x81fc7fc
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a574(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a784(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827caa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827caa4;
L0827caa4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    if (r0 != 0) goto L0827caba;
L0827caae:
    r2 = 0x060DB841u;
    r3 = 0x0000009Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827caba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    if (r0 != 0) goto L0827caca;
L0827cabe:
    r2 = 0x060DB8BAu;
    r3 = 0x0000009Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827caca:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r0 != 0) goto L0827cada;
L0827cace:
    r2 = 0x060DB92Du;
    r3 = 0x0000009Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cada:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_0827a574(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0827cb1e;
L0827cae4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r7 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r5;
    r0 = ext_0827a784(r0, r1, r2, r3);
    if (r0 == 0) goto L0827cb02;
L0827caf4:
    r2 = 0x060DB9A0u;
    r3 = 0x000000A9u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cb02:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31)) = (uint8_t)r3;
L0827cb1a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827cb1e:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827cbac;
L0827cb26:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r4;
    r0 = ext_0827a784(r0, r1, r2, r3);
    if (r0 == 0) goto L0827cb44;
L0827cb36:
    r2 = 0x060DBA0Eu;
    r3 = 0x000000B9u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cb44:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 70)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 74)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 75)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 78)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 79)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 81)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 82)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 83)) = (uint8_t)r3;
    goto L0827cb1a;
L0827cbac:
    r2 = 0x060DBA7Cu;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x000000D3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return ext_081fc7fc(r0, r1, r2, r3);
    return r0;
}
