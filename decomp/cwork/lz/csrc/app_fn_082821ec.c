/*
 * app_fn_082821EC -- S865 stock function at 0x082821ec.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the render's IT-block arms transcribed as the two
 * explicit cases (index 2 uses the +0x30/+48 slots, other
 * indices the computed slots). The render's frame spill
 * slots are dead, so no frame is retained. The masked
 * key comparisons are unsigned, as the render's carry
 * tests leave them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828210c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828216c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082821ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x142416FCu;
    uint32_t sel, val;
    if (a0 == 2) {
        sel = base + 0x00000030u;
        val = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 48);
    } else {
        sel = base + ((a0 + 5) << 2);
        val = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
            (base + (a0 << 2)) + 20);
    }
    if (val != 0) {
        uint32_t key = *(volatile uint32_t *)(uintptr_t)val & ~0xC0000000u;
        if (key >= a1)
            return 0;
    }
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x142416F8u;
    if (b == 4)
        return ext_0828210c(a0, a1, a2, b);
    ext_0828216c(a0, a1, a2, b);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)sel;
    if (w == 0)
        return 0x03FFFFF2u;
    uint32_t key2 = *(volatile uint32_t *)(uintptr_t)w & ~0xC0000000u;
    if (key2 >= a1)
        return 0;
    return 0x03FFFFF2u;
}
