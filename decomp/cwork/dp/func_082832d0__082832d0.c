/*
 * func_082832d0 — S865 CM4 image, flash 0x082832D0, 24 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082832d0  push {r4, lr}
 *   0x082832d2  ldr r4, [pc, #0x14]
 *   0x082832d4  ldr r3, [r4]
 *   0x082832d6  cbnz r3, #0x82832de
 *   0x082832d8  bl #0x81fc620
 *   0x082832dc  str r0, [r4]
 *   0x082832de  ldr r0, [r4]
 *   0x082832e0  pop.w {r4, lr}
 *   0x082832e4  b.w #0x81fc626
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082832d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082832d0;
L082832d0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142418C0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L082832de;
L082832d8:
    r0 = ext_081fc620(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
L082832de:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
