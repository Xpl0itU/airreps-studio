/*
 * func_0820c1fc — S865 CM4 image, flash 0x0820C1FC, 24 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820c1fc  push {r4}
 *   0x0820c1fe  mov r3, r0
 *   0x0820c200  cbz r0, #0x820c20c
 *   0x0820c202  cbz r2, #0x820c20c
 *   0x0820c204  ldr r4, [sp], #4
 *   0x0820c208  b.w #0x82665c0
 *   0x0820c20c  mov r0, r3
 *   0x0820c20e  ldr r4, [sp], #4
 *   0x0820c212  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0820c1fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820c1fc;
L0820c1fc:
    *(uint32_t *)(_frame + 1020) = r4;
    r3 = r0;
    if (r0 == 0) goto L0820c20c;
L0820c202:
    if (r2 == 0) goto L0820c20c;
L0820c204:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L0820c20c:
    r0 = r3;
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
