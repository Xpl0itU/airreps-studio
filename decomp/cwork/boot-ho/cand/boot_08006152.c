/*
 * boot_08006152 — boot region, flash 0x08006152, entry of shared-body
 * unit span [0x08006152, 0x0800616C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08006152  push {r4, r5, lr}
 *   0x08006154  mov.w r4, #0x380
 *   0x08006158  and r5, r1, #0x80000000
 *   0x0800615c  bic r1, r1, #0x80000000
 *   0x08006160  b #0x8005f9c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_08006152"), used))
uint32_t boot_08006152(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006152;
L08006152:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000380u;
    r5 = (r1 & 0x80000000u);
    r1 = (r1 & ~0x80000000u);
    return r0;
    return r0;
}
