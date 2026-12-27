/*
 * boot_08004d80 — boot region, flash 0x08004D80, entry of shared-body
 * unit span [0x08004D80, 0x08004D98).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004d80  push {r0, r1, r2, lr}
 *   0x08004d82  mov r2, sp
 *   0x08004d84  add r1, sp, #4
 *   0x08004d86  bl #0x8004c88
 *   0x08004d8a  cbz r0, #0x8004d8e
 *   0x08004d8c  b #0x8004d8c
 *   0x08004d8e  ldr r3, [sp, #4]
 *   0x08004d90  ldr r0, [r3, #0x14]
 *   0x08004d92  add sp, #0xc
 *   0x08004d94  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08004c88(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004d80"), used))
uint32_t boot_08004d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08004d80;
L08004d80:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = (uint32_t)(uintptr_t)(_frame + 1008);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_08004c88(r0, r1, r2, r3);
    if (r0 == 0) goto L08004d8e;
L08004d8c:
    goto L08004d8c;
L08004d8e:
    r3 = *(volatile uint32_t *)((_frame + 1012));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    return r0; /* ldr pc, [sp..] */
    return r0;
}
