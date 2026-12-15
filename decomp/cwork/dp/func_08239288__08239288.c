/*
 * func_08239288 — S865 CM4 image, flash 0x08239288, 20 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08239288  cbz r0, #0x8239296
 *   0x0823928a  movs r3, #0
 *   0x0823928c  strb.w r3, [r0, #0x34]
 *   0x08239290  str r3, [r0, #0x3c]
 *   0x08239292  mov r0, r3
 *   0x08239294  bx lr
 *   0x08239296  mov.w r0, #-1
 *   0x0823929a  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08239288(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08239288;
L08239288:
    if (r0 == 0) goto L08239296;
L0823928a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60)) = (uint32_t)r3;
    r0 = r3;
    return r0;
L08239296:
    r0 = 0xFFFFFFFFu;
    return r0;
    return r0;
}
