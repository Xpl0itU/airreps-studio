/*
 * func_082d3114 — S865 CM4 image, flash 0x082D3114, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d3114  push {r4, lr}
 *   0x082d3116  strb r3, [r0, #0xf]
 *   0x082d3118  ldrb.w r3, [sp, #8]
 *   0x082d311c  strb r3, [r0, #0x10]
 *   0x082d311e  movs r4, #2
 *   0x082d3120  movs r3, #0
 *   0x082d3122  strb r4, [r0, #0xc]
 *   0x082d3124  strb r1, [r0, #0xd]
 *   0x082d3126  strb r2, [r0, #0xe]
 *   0x082d3128  strb r3, [r0, #0x11]
 *   0x082d312a  strb r3, [r0, #0x12]
 *   0x082d312c  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082d3114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d3114;
L082d3114:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1024));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r3;
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
