/*
 * set_register_field_from_arg__081d7228 -- S865 stock function at 0x081d7228.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and the
 * shift-helper scaffolding dropped; behaviour transcribed
 * block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t set_register_field_from_arg__081d7228(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (a0 > 0x1000u)
        return ~1u;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14206D6C;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 12);
    w &= ~0x0FF00000u;
    w &= ~0x000F0000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 12) = w;
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 12) =
        cur | (a0 << 16);
    return 0;
}
