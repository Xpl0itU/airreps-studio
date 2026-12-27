/*
 * boot_08003216 — boot region, flash 0x08003216, entry of shared-body
 * unit span [0x080031FC, 0x08003230).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08003216  ldr r2, [pc, #0x10]
 *   0x08003218  ldr r0, [pc, #0x10]
 *   0x0800321a  ldr.w r3, [r2, #0x168]
 *   0x0800321e  add r1, r3
 *   0x08003220  str.w r1, [r2, #0x168]
 *   0x08003224  add r0, r3
 *   0x08003226  bx lr
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_08003216"), used))
uint32_t boot_08003216(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08003216;
L08003216:
    r2 = 0x04015000u;
    r0 = 0x04019A70u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 360));
    r1 = r1 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 360)) = (uint32_t)r1;
    r0 = r0 + r3;
    return r0;
    return r0;
}
