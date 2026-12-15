/*
 * func_0820cbe8 — S865 CM4 image, flash 0x0820CBE8, 32 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820cbe8  ldr r3, [pc, #0x1c]
 *   0x0820cbea  mov.w r2, #0x1f4
 *   0x0820cbee  str r2, [r3]
 *   0x0820cbf0  ldr r2, [pc, #0x18]
 *   0x0820cbf2  movs r3, #0
 *   0x0820cbf4  str r3, [r2]
 *   0x0820cbf6  ldr r2, [pc, #0x18]
 *   0x0820cbf8  strb r3, [r2]
 *   0x0820cbfa  ldr r2, [pc, #0x18]
 *   0x0820cbfc  str r3, [r2]
 *   0x0820cbfe  ldr r2, [pc, #0x18]
 *   0x0820cc00  str r3, [r2]
 *   0x0820cc02  ldr r2, [pc, #0x18]
 *   0x0820cc04  str r3, [r2]
 *   0x0820cc06  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0820cbe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820cbe8;
L0820cbe8:
    r3 = 0x14207318u;
    r2 = 0x000001F4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x14232CD8u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x14232CF4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x14232CF0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x14232CF8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x14232CE4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    return r0;
    return r0;
}
