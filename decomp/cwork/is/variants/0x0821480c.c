/*
 * find_first_free_slot3__0821480c -- S865 stock function at 0x0821480c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slot is dead, so no
 * frame is retained. The three early exits return the
 * table base plus 0x14 times the index the render leaves
 * in the return path (0, 1 or 2).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t find_first_free_slot3__0821480c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t base = 0x142330B8u;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 16) == 0)
        return base;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 36) == 0)
        return base + 0x00000014u;
    uint32_t b56 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 56);
    if (b56 == 0)
        return base + 0x00000028u;
    ext_08309260(0x08339484u, 0x060778C8u, 0u, b56);
    return 0;
}
