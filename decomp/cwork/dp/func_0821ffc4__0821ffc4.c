/*
 * func_0821ffc4 — S865 CM4 image, flash 0x0821FFC4, 82 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821ffc4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0821ffc8  ldr r4, [pc, #0x4c]
 *   0x0821ffca  mov r3, r0
 *   0x0821ffcc  mov r6, r0
 *   0x0821ffce  mov r8, r1
 *   0x0821ffd0  ldr r0, [pc, #0x48]
 *   0x0821ffd2  ldr r1, [pc, #0x4c]
 *   0x0821ffd4  mov r7, r2
 *   0x0821ffd6  movs r2, #1
 *   0x0821ffd8  bl #0x8309260
 *   0x0821ffdc  bl #0x821f998
 *   0x0821ffe0  ldrb r2, [r4, #4]
 *   0x0821ffe2  ldrb r3, [r4, #0xc]
 *   0x0821ffe4  orrs r3, r2
 *   0x0821ffe6  beq #0x822000e
 *   0x0821ffe8  ldrb.w r5, [r4, #0x3c]
 *   0x0821ffec  cbnz r5, #0x8220012
 *   0x0821ffee  bl #0x82832d0
 *   0x0821fff2  movs r3, #1
 *   0x0821fff4  strb.w r3, [r4, #0x3c]
 *   0x0821fff8  strd r7, r8, [r4, #0x40]
 *   0x0821fffc  strb.w r6, [r4, #0x3d]
 *   0x08220000  bl #0x821fc88
 *   0x08220004  bl #0x82832ec
 *   0x08220008  mov r0, r5
 *   0x0822000a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0822000e  ldr r0, [pc, #0x14]
 *   0x08220010  b #0x822000a
 *   0x08220012  ldr r0, [pc, #0x14]
 *   0x08220014  b #0x822000a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fc88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821ffc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821ffc4;
L0821ffc4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14234754u;
    r3 = r0;
    r6 = r0;
    r8 = r1;
    r0 = 0x08338C88u;
    r1 = 0x06083261u;
    r7 = r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821f998(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822000e;
L0821ffe8:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    if (r5 != 0) goto L08220012;
L0821ffee:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) + 4) = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61)) = (uint8_t)r6;
    r0 = ext_0821fc88(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r5;
L0822000a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822000e:
    r0 = 0x03FFFFF1u;
    goto L0822000a;
L08220012:
    r0 = 0x03FFFFF9u;
    goto L0822000a;
    return r0;
}
