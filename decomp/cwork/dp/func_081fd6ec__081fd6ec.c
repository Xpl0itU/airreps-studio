/*
 * func_081fd6ec — S865 CM4 image, flash 0x081FD6EC, 58 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fd6ec  push {r0, r1, r4, r5, r6, lr}
 *   0x081fd6ee  mov r4, sp
 *   0x081fd6f0  stm.w r4, {r0, r1}
 *   0x081fd6f4  ldr r5, [pc, #0x30]
 *   0x081fd6f6  movs r0, #9
 *   0x081fd6f8  ldr r6, [r5, #0x44]
 *   0x081fd6fa  bl #0x81fd598
 *   0x081fd6fe  ldrb.w r5, [r5, #0x40]
 *   0x081fd702  cbz r5, #0x81fd712
 *   0x081fd704  ldm.w r4, {r0, r1}
 *   0x081fd708  mov r3, r6
 *   0x081fd70a  add sp, #8
 *   0x081fd70c  pop.w {r4, r5, r6, lr}
 *   0x081fd710  bx r3
 *   0x081fd712  ldr r1, [pc, #0x18]
 *   0x081fd714  mov.w r2, #0x13e
 *   0x081fd718  add.w r0, r1, #0x4f
 *   0x081fd71c  bl #0x8267e20
 *   0x081fd720  mov r0, r5
 *   0x081fd722  add sp, #8
 *   0x081fd724  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fd6ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd6ec;
L081fd6ec:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = (uint32_t)(uintptr_t)(_frame + 1000);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r5 = 0x14231E0Cu;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    if (r5 == 0) goto L081fd712;
L081fd704:
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r3 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd712:
    r1 = 0x0605DB1Fu;
    r2 = 0x0000013Eu;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
