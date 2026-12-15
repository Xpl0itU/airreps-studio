/*
 * func_0828a56c — S865 CM4 image, flash 0x0828A56C, 18 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a56c  ldr r3, [r7, #8]
 *   0x0828a56e  str r3, [sp, #0x48]
 *   0x0828a570  ldrh r3, [r7, #0xc]
 *   0x0828a572  ldr r0, [pc, #0x1a8]
 *   0x0828a574  str r5, [sp, #0x44]
 *   0x0828a576  str r3, [sp, #0x4c]
 *   0x0828a578  add r2, sp, #0x44
 *   0x0828a57a  movs r1, #0
 *   0x0828a57c  b #0x828a430
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0828a56c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a56c;
L0828a56c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 1096)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x30000026u;
    *(volatile uint32_t *)((_frame + 1092)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 1100)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
