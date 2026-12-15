/*
 * func_082b5480 — S865 CM4 image, flash 0x082B5480, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b5480  ldrh r3, [r0]
 *   0x082b5482  add r0, r3
 *   0x082b5484  ldrh.w r3, [r0, #5]
 *   0x082b5488  strh r3, [r1, #6]
 *   0x082b548a  ldrh.w r3, [r0, #7]
 *   0x082b548e  strh r3, [r1, #8]
 *   0x082b5490  ldrh.w r3, [r0, #1]
 *   0x082b5494  strh r3, [r1, #2]
 *   0x082b5496  ldrh.w r3, [r0, #3]
 *   0x082b549a  strh r3, [r1, #4]
 *   0x082b549c  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082b5480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b5480;
L082b5480:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = r0 + r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r3;
    return r0;
    return r0;
}
