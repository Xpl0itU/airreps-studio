/*
 * func_082173c8 — S865 CM4 image, flash 0x082173C8, 102 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082173c8  push {r4, r5, r6, r7, lr}
 *   0x082173ca  sub sp, #0x2c
 *   0x082173cc  mov r7, r1
 *   0x082173ce  str r0, [sp, #0x14]
 *   0x082173d0  add r1, sp, #0x14
 *   0x082173d2  movs r0, #1
 *   0x082173d4  mov r6, r2
 *   0x082173d6  bl #0x82186b8
 *   0x082173da  mov r5, r0
 *   0x082173dc  cbz r0, #0x8217428
 *   0x082173de  ldrb.w r4, [r0, #0x7e]
 *   0x082173e2  cbz r4, #0x821742a
 *   0x082173e4  mov r0, r7
 *   0x082173e6  bl #0x82172a4
 *   0x082173ea  movs r3, #0xd
 *   0x082173ec  strb.w r3, [sp, #0x1c]
 *   0x082173f0  strb.w r3, [sp, #0x18]
 *   0x082173f4  movs r3, #0
 *   0x082173f6  movs r2, #2
 *   0x082173f8  strb.w r0, [sp, #0x20]
 *   0x082173fc  strb.w r3, [r5, #0x7e]
 *   0x08217400  mov r4, r0
 *   0x08217402  add r1, sp, #0x18
 *   0x08217404  ldr r0, [sp, #0x14]
 *   0x08217406  strh.w r2, [sp, #0x1a]
 *   0x0821740a  bl #0x8293718
 *   0x0821740e  mov r5, r0
 *   0x08217410  strd r4, r5, [sp, #4]
 *   0x08217414  ldr r1, [pc, #0x18]
 *   0x08217416  ldr r0, [pc, #0x1c]
 *   0x08217418  str r6, [sp]
 *   0x0821741a  mov r3, r7
 *   0x0821741c  movs r2, #4
 *   0x0821741e  bl #0x8309260
 *   0x08217422  mov r0, r5
 *   0x08217424  add sp, #0x2c
 *   0x08217426  pop {r4, r5, r6, r7, pc}
 *   0x08217428  mov r4, r0
 *   0x0821742a  mov r5, r4
 *   0x0821742c  b #0x8217410
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082172a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293718(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082173c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082173c8;
L082173c8:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r2;
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08217428;
L082173de:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 126));
    if (r4 == 0) goto L0821742a;
L082173e4:
    r0 = r7;
    r0 = ext_082172a4(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 126)) = (uint8_t)r3;
    r4 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r2;
    r0 = ext_08293718(r0, r1, r2, r3);
    r5 = r0;
L08217410:
    *(volatile uint32_t *)((_frame + 964)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r5;
    r1 = 0x0607A346u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r6;
    r3 = r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08217428:
    r4 = r0;
L0821742a:
    r5 = r4;
    goto L08217410;
    return r0;
}
