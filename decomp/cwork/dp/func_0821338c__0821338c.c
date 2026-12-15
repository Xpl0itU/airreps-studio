/*
 * func_0821338c — S865 CM4 image, flash 0x0821338C, 12 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821338c  cbz r0, #0x8213392
 *   0x0821338e  ldrb r0, [r0, #0xe]
 *   0x08213390  bx lr
 *   0x08213392  mov.w r0, #-1
 *   0x08213396  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0821338c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821338c;
L0821338c:
    if (r0 == 0) goto L08213392;
L0821338e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    return r0;
L08213392:
    r0 = 0xFFFFFFFFu;
    return r0;
    return r0;
}
