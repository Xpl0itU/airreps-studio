/*
 * fn_082ac3d2 — S865 CM4 image, flash 0x082AC3D2, 602 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac3d2  mov r0, r4
 *   0x082ac3d4  pop.w {r3, r4, r5, lr}
 *   0x082ac3d8  b.w #0x82ac5fc
 *   0x082ac5fc  push {r3, r4, r5, lr}
 *   0x082ac5fe  movs r1, #2
 *   0x082ac600  mov r5, r0
 *   0x082ac602  movw r0, #0xfc03
 *   0x082ac606  bl #0x82abdb2
 *   0x082ac60a  mov r4, r0
 *   0x082ac60c  cbz r0, #0x82ac628
 *   0x082ac60e  ldrh r3, [r0]
 *   0x082ac610  ldr r2, [pc, #0x18]
 *   0x082ac612  add r3, r0
 *   0x082ac614  ldrb r2, [r2]
 *   0x082ac616  strb r2, [r3, #6]
 *   0x082ac618  mov r0, r5
 *   0x082ac61a  bl #0x8309150
 *   0x082ac61e  mov r0, r4
 *   0x082ac620  bl #0x82abc2c
 *   0x082ac624  movs r0, #0
 *   0x082ac626  pop {r3, r4, r5, pc}
 *   0x082ac628  movs r0, #1
 *   0x082ac62a  b #0x82ac626
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac3d2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac3d2;
L082ac3d2:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ac5fc;
L082ac5fc:
    *(uint32_t *)(_frame + 1024) = r3;
    *(uint32_t *)(_frame + 1028) = r4;
    *(uint32_t *)(_frame + 1032) = r5;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFC03u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac628;
L082ac60e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x14208AE4u;
    r3 = r3 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac626:
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ac628:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac626;
    return r0;
}
