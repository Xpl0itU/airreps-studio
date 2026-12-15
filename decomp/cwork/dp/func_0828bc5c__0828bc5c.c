/*
 * func_0828bc5c — S865 CM4 image, flash 0x0828BC5C, 32 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828bc5c  movs r3, #0
 *   0x0828bc5e  movs r2, #1
 *   0x0828bc60  strb.w r3, [r0, #0x58]
 *   0x0828bc64  strh.w r3, [r0, #0x56]
 *   0x0828bc68  str r3, [r0, #0x38]
 *   0x0828bc6a  strb.w r3, [r0, #0x64]
 *   0x0828bc6e  ldr r3, [pc, #0xc]
 *   0x0828bc70  strh.w r2, [r0, #0x52]
 *   0x0828bc74  strb.w r2, [r0, #0x5a]
 *   0x0828bc78  str r3, [r0, #0x40]
 *   0x0828bc7a  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0828bc5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828bc5c;
L0828bc5c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 88)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 86)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 100)) = (uint8_t)r3;
    r3 = 0x0828A2C9u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 82)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 90)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64)) = (uint32_t)r3;
    return r0;
    return r0;
}
