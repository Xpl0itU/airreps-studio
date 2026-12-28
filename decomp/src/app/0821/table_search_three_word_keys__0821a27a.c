/*
 * table_search_three_word_keys__0821a27a -- S865 stock function at 0x0821a27a.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Six 0x20-stride entries, three
 * words each; a match returns the entry base + 0xC, no
 * match returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t table_search_three_word_keys__0821a27a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    for (uint32_t i = 0;; i++) {
        if (i == 6u)
            return 0;
        uint32_t p = a0 + 0x20u * i;
        if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 28) == a1)
            return a0 + (i << 5) + 0xCu;
        if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 32) == a1)
            return a0 + (i << 5) + 0xCu;
        if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 36) == a1)
            return a0 + (i << 5) + 0xCu;
    }
}
