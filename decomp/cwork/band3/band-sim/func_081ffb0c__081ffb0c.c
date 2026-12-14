/*
 * func_081ffb0c — S865 CM4 image, flash 0x081FFB0C, 200 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x081ffb0c  push {r4, r5, r6, r7, lr}
 *   0x081ffb0e  ldr r5, [pc, #0xc4]
 *   0x081ffb10  ldr r2, [r5]
 *   0x081ffb12  sub sp, #0x24
 *   0x081ffb14  mov r6, r0
 *   0x081ffb16  cbnz r2, #0x81ffb24
 *   0x081ffb18  ldr r1, [pc, #0xbc]
 *   0x081ffb1a  ldr r0, [pc, #0xc0]
 *   0x081ffb1c  bl #0x8309260
 *   0x081ffb20  add sp, #0x24
 *   0x081ffb22  pop {r4, r5, r6, r7, pc}
 *   0x081ffb24  bl #0x8221b84
 *   0x081ffb28  ldr r1, [pc, #0xb4]
 *   0x081ffb2a  str r0, [sp]
 *   0x081ffb2c  mov r4, r0
 *   0x081ffb2e  mov r3, r6
 *   0x081ffb30  ldr r0, [pc, #0xa8]
 *   0x081ffb32  movs r2, #2
 *   0x081ffb34  bl #0x8309260
 *   0x081ffb38  cmp r6, #1
 *   0x081ffb3a  beq #0x81ffb20
 *   0x081ffb3c  ldr r3, [r5]
 *   0x081ffb3e  ldrh r0, [r3, #4]
 *   0x081ffb40  bl #0x827788c
 *   0x081ffb44  ldr r3, [r5]
 *   0x081ffb46  ldrb r1, [r3, #0x1c]
 *   0x081ffb48  ldr r0, [r3, #0x18]
 *   0x081ffb4a  bl #0x827761c
 *   0x081ffb4e  ldr r0, [pc, #0x94]
 *   0x081ffb50  bl #0x8275004
 *   0x081ffb54  movs r0, #1
 *   0x081ffb56  bl #0x81feb50
 *   0x081ffb5a  ldr r3, [pc, #0x8c]
 *   0x081ffb5c  ldr r2, [r3]
 *   0x081ffb5e  ldrb r3, [r2, #4]
 *   0x081ffb60  cmp r4, #0x40
 *   0x081ffb62  orr r3, r3, #4
 *   0x081ffb66  strb r3, [r2, #4]
 *   0x081ffb68  bne #0x81ffbbe
 *   0x081ffb6a  bl #0x821e998
 *   0x081ffb6e  mov r4, r0
 *   0x081ffb70  cbz r0, #0x81ffbca
 *   0x081ffb72  movs r2, #6
 *   0x081ffb74  movs r7, #0
 *   0x081ffb76  mov r1, r0
 *   0x081ffb78  add r0, sp, #0x14
 *   0x081ffb7a  strd r7, r7, [sp, #0x14]
 *   0x081ffb7e  str r7, [sp, #0x1c]
 *   0x081ffb80  bl #0x820c1e6
 *   0x081ffb84  mov.w r3, #0x100
 *   0x081ffb88  add r0, sp, #0x14
 *   0x081ffb8a  str r3, [sp, #0x1c]
 *   0x081ffb8c  bl #0x81ff8f0
 *   0x081ffb90  mov r1, r4
 *   0x081ffb92  movs r0, #1
 *   0x081ffb94  bl #0x81fed7c
 *   0x081ffb98  mov r1, r0
 *   0x081ffb9a  str r0, [sp, #0xc]
 *   0x081ffb9c  mov r0, r7
 *   0x081ffb9e  bl #0x81fec5c
 *   0x081ffba2  ldr r1, [sp, #0xc]
 *   0x081ffba4  movs r2, #1
 *   0x081ffba6  mov r0, r7
 *   0x081ffba8  bl #0x81febf4
 *   0x081ffbac  ldr r3, [r5]
 *   0x081ffbae  ldr r3, [r3, #8]
 *   0x081ffbb0  cmp r3, #0
 *   0x081ffbb2  beq #0x81ffb20
 *   0x081ffbb4  cmp r6, #3
 *   0x081ffbb6  beq #0x81ffb20
 *   0x081ffbb8  ldr r1, [pc, #0x30]
 *   0x081ffbba  movs r2, #0
 *   0x081ffbbc  b #0x81ffb1a
 *   0x081ffbbe  tst.w r4, #0x30
 *   0x081ffbc2  beq #0x81ffbca
 *   0x081ffbc4  bl #0x8221a30
 *   0x081ffbc8  b #0x81ffb6e
 *   0x081ffbca  movs r1, #0xff
 *   0x081ffbcc  mov r0, r1
 *   0x081ffbce  bl #0x81ff084
 *   0x081ffbd2  b #0x81ffbac
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081feb50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827761c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827788c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ffb0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ffb0c;
L081ffb0c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231F4Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0;
    if (r2 != 0) goto L081ffb24;
L081ffb18:
    r1 = 0x0606038Fu;
L081ffb1a:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffb20:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ffb24:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x060603D0u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r4 = r0;
    r3 = r6;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffb20;
L081ffb3c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0827788c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = ext_0827761c(r0, r1, r2, r3);
    r0 = 0x0830FB00u;
    r0 = ext_08275004(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081feb50(r0, r1, r2, r3);
    r3 = 0x14231F50u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { int64_t _d = (int64_t)(r4) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000040u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r3;
    if (!fZ) goto L081ffbbe;
L081ffb6a:
    r0 = ext_0821e998(r0, r1, r2, r3);
L081ffb6e:
    r4 = r0;
    if (r0 == 0) goto L081ffbca;
L081ffb72:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 988)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r7;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r1 = r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = r7;
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_081febf4(r0, r1, r2, r3);
L081ffbac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffb20;
L081ffbb4:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffb20;
L081ffbb8:
    r1 = 0x0606041Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ffb1a;
L081ffbbe:
    _res = (r4 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffbca;
L081ffbc4:
    r0 = ext_08221a30(r0, r1, r2, r3);
    goto L081ffb6e;
L081ffbca:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    goto L081ffbac;
    return r0;
}
