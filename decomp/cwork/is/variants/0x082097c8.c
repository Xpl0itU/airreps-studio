/*
 * table_find_by_halfword__082097c8 -- S865 stock function at 0x082097c8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. A match returns the entry
 * address (the render's r0 at the compare), not the
 * halfword, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t table_find_by_halfword__082097c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t count = *(volatile uint8_t *)(uintptr_t)0x142329E0u;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x142329DCu;
    for (uint32_t i = 0; count > i; i++) {
        uint32_t entry = 0x27u * i + base;
        uint32_t h = *(volatile uint16_t *)(uintptr_t)entry;
        if (h == a0)
            return entry;
    }
    ext_08309260(0x08338CA4u, 0x0606BCE5u, 1u, a0);
    return 0;
}
