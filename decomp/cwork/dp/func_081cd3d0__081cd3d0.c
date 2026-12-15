/*
 * func_081cd3d0 — S865 CM4 image, flash 0x081CD3D0, 20 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081cd3d0  sub sp, #8
 *   0x081cd3d2  ldr r3, [r0, #0xc]
 *   0x081cd3d4  str r3, [sp, #4]
 *   0x081cd3d6  ldr r3, [r0, #0xc]
 *   0x081cd3d8  bic r3, r3, #1
 *   0x081cd3dc  str r3, [r0, #0xc]
 *   0x081cd3de  ldr r0, [sp, #4]
 *   0x081cd3e0  add sp, #8
 *   0x081cd3e2  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081cd3d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cd3d0;
L081cd3d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint32_t *)((_frame + 1020)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
