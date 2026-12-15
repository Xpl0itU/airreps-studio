/*
 * func_081e68e0 — S865 CM4 image, flash 0x081E68E0, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e68e0  cbz r1, #0x81e68f8
 *   0x081e68e2  cbz r0, #0x81e68f8
 *   0x081e68e4  ldrb r3, [r1]
 *   0x081e68e6  strb r3, [r0]
 *   0x081e68e8  ldr r3, [r1, #0x10]
 *   0x081e68ea  strb r3, [r0, #4]
 *   0x081e68ec  ldrh r3, [r1, #4]
 *   0x081e68ee  strh r3, [r0, #2]
 *   0x081e68f0  ldrb r3, [r1, #1]
 *   0x081e68f2  strb r3, [r0, #1]
 *   0x081e68f4  movs r0, #0
 *   0x081e68f6  bx lr
 *   0x081e68f8  mov.w r0, #-1
 *   0x081e68fc  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081e68e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e68e0;
L081e68e0:
    if (r1 == 0) goto L081e68f8;
L081e68e2:
    if (r0 == 0) goto L081e68f8;
L081e68e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081e68f8:
    r0 = 0xFFFFFFFFu;
    return r0;
    return r0;
}
