/*
 * func_08212b9c — S865 CM4 image, flash 0x08212B9C, 34 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08212b9c  push {r4, lr}
 *   0x08212b9e  ldr r3, [pc, #0x20]
 *   0x08212ba0  ldr r3, [r3]
 *   0x08212ba2  cbz r3, #0x8212bbc
 *   0x08212ba4  ldr r4, [r3, #4]
 *   0x08212ba6  cbz r4, #0x8212bbc
 *   0x08212ba8  ldr r0, [pc, #0x18]
 *   0x08212baa  bl #0x820e4b2
 *   0x08212bae  ldr r1, [pc, #0x14]
 *   0x08212bb0  uxth r2, r0
 *   0x08212bb2  mov r0, r4
 *   0x08212bb4  pop.w {r4, lr}
 *   0x08212bb8  b.w #0x8288c94
 *   0x08212bbc  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08212b9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08212b9c;
L08212b9c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1423300Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08212bbc;
L08212ba4:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r4 == 0) goto L08212bbc;
L08212ba8:
    r0 = 0x08310E87u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E87u;
    r2 = r0 & 0xFFFFu;
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08212bbc:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
