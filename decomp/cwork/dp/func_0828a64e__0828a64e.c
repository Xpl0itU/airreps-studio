/*
 * func_0828a64e — S865 CM4 image, flash 0x0828A64E, 916 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a64e  str r3, [sp, #0x44]
 *   0x0828a650  ldrb r3, [r7, #8]
 *   0x0828a652  strb.w r3, [r5, #0x3b]
 *   0x0828a656  add r2, sp, #0x44
 *   0x0828a658  movs r1, #0x41
 *   0x0828a65a  mov r0, r5
 *   0x0828a65c  bl #0x828c988
 *   0x0828a660  cbz r0, #0x828a66a
 *   0x0828a662  ldrh r3, [r5, #0x34]
 *   0x0828a664  orr r3, r3, #1
 *   0x0828a668  strh r3, [r5, #0x34]
 *   0x0828a66a  movs r2, #0
 *   0x0828a66c  movs r1, #0x42
 *   0x0828a66e  b #0x828a7b0
 *   0x0828a7b0  mov r0, r5
 *   0x0828a7b2  bl #0x828c988
 *   0x0828a7b6  b #0x828a9de
 *   0x0828a9de  mov r4, r0
 *   0x0828a9e0  b #0x828a436
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828a64e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a64e;
L0828a64e:
    *(volatile uint32_t *)((_frame + 1092)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    if (r0 == 0) goto L0828a66a;
L0828a662:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
L0828a66a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a7b0;
L0828a7b0:
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a9de;
L0828a9de:
    r4 = r0;
    return r0;
    return r0;
}
