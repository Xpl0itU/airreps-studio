/*
 * find_nearest_entry_above__081fcb3c -- S865 stock function at 0x081fcb3c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The scan keeps the entry whose
 * signed (key - target) difference is the smallest
 * positive one, with the render's signed compare
 * semantics transcribed exactly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t find_nearest_entry_above__081fcb3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t best = 0;
    for (uint32_t i = 0; i != 0x0000000Eu; i++) {
        uint32_t ent = 0x142319CCu + (i << 4);
        if (*(volatile uint32_t *)(uintptr_t)ent == 0)
            continue;
        uint32_t d = *(volatile uint32_t *)((uint8_t *)(uintptr_t)ent + 8)
            - a0;
        if ((int32_t)d <= 0)
            continue;
        if (best == 0) {
            best = ent;
            continue;
        }
        uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)best + 8)
            - a0;
        if ((int32_t)(d - cur) < 0)
            best = ent;
    }
    return best;
}
