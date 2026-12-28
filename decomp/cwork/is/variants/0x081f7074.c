/*
 * alloc_first_free_slot__081f7074 -- S865 stock function at 0x081f7074.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t alloc_first_free_slot__081f7074(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x1423133Cu;
    if (head == 0) return 0;
    for (uint32_t i = 0;; i++) {
        if (i == 10u) return 0;
        uint32_t off = 20u * i;
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)(head + 0x10u)
                                           + off);
        if (b == 0) {
            ext_082665c0(head + off, 0u, 0x14u, i);
            uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1423133Cu;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)(w + off) + 16) = 1u;
            return w + off;
        }
    }
}
