/*
 * boot_08003044 — boot region, flash 0x08003044, entry of shared-body
 * unit span [0x08003000, 0x0800304E).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08003044  bl #0x8003044
 *   0x08003048  orr r0, r0, #1
 *   0x0800304c  bx r0
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003044(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08003044"), used))
uint32_t boot_08003044(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08003044;
L08003044:
    r0 = func_08003044(r0, r1, r2, r3);
    r0 = (r0 | 0x00000001u);
    return r0;
    return r0;
}
