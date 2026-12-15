/*
 * func_08287cb0 — S865 CM4 image, flash 0x08287CB0, 16 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08287cb0  ldr r3, [pc, #0xc]
 *   0x08287cb2  ldr r3, [r3]
 *   0x08287cb4  cbz r3, #0x8287cbe
 *   0x08287cb6  cbz r0, #0x8287cbe
 *   0x08287cb8  ldrh r0, [r0, #4]
 *   0x08287cba  b.w #0x8287c8c
 *   0x08287cbe  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08287cb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08287cb0;
L08287cb0:
    r3 = 0x142418C9u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08287cbe;
L08287cb6:
    if (r0 == 0) goto L08287cbe;
L08287cb8:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    return r0;
L08287cbe:
    return r0;
    return r0;
}
