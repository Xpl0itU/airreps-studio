/*
 * boot_080085d2 — boot region, flash 0x080085D2, entry of shared-body
 * unit span [0x08008564, 0x08008624).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080085d2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_080085d2"), used))
uint32_t boot_080085d2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080085d2;
L080085d2:
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    r7 = *(uint32_t *)(_frame + 1036);
    r8 = *(uint32_t *)(_frame + 1040);
    r9 = *(uint32_t *)(_frame + 1044);
    r10 = *(uint32_t *)(_frame + 1048);
    return r0;
    return r0;
}
