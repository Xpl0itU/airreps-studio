/*
 * func_082d5d0c — S865 CM4 image, flash 0x082D5D0C, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d5d0c  ldr r3, [pc, #0x18]
 *   0x082d5d0e  movw r2, #0x1094
 *   0x082d5d12  ldrb r1, [r3, r2]
 *   0x082d5d14  cbz r1, #0x82d5d26
 *   0x082d5d16  movs r1, #0
 *   0x082d5d18  strb r1, [r3, r2]
 *   0x082d5d1a  movs r2, #1
 *   0x082d5d1c  ldrb r3, [r3]
 *   0x082d5d1e  ldr r1, [pc, #0xc]
 *   0x082d5d20  mov r0, r2
 *   0x082d5d22  b.w #0x81fd344
 *   0x082d5d26  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082d5d0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5d0c;
L082d5d0c:
    r3 = 0x04025B98u;
    r2 = 0x1094u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    if (r1 == 0) goto L082d5d26;
L082d5d16:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint8_t)r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x060CD687u;
    r0 = r2;
    return r0;
L082d5d26:
    return r0;
    return r0;
}
