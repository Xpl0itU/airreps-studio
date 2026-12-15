/*
 * func_081fc33c — S865 CM4 image, flash 0x081FC33C, 44 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fc33c  push {r2, r3}
 *   0x081fc33e  push {r4, lr}
 *   0x081fc340  sub sp, #0x18
 *   0x081fc342  add r4, sp, #0x20
 *   0x081fc344  str r1, [sp, #0xc]
 *   0x081fc346  ldr r3, [r4], #4
 *   0x081fc34a  str r3, [sp, #8]
 *   0x081fc34c  bl #0x81fc234
 *   0x081fc350  ldrd r3, r2, [sp, #8]
 *   0x081fc354  str r4, [sp]
 *   0x081fc356  movs r1, #3
 *   0x081fc358  str r4, [sp, #0x14]
 *   0x081fc35a  bl #0x8309560
 *   0x081fc35e  add sp, #0x18
 *   0x081fc360  pop.w {r4, lr}
 *   0x081fc364  add sp, #8
 *   0x081fc366  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fc33c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fc33c;
L081fc33c:
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = lr_;
    r4 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = ext_081fc234(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 992));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    r0 = ext_08309560(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    return r0;
    return r0;
}
