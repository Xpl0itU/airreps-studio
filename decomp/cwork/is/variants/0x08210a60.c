/*
 * find_and_clear_table_record__08210a60 -- S865 stock function at 0x08210a60.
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

uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t find_and_clear_table_record__08210a60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    ext_08309260(0x08339484u, 0x060752C2u, 1u, a0);
    const uint32_t base = 0x14232D58u;
    uint32_t p = base;
    for (uint32_t i = 0; i != 4u; i++) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 164);
        if (w == a0) {
            uint32_t off = i * 0xACu;
            *(volatile uint8_t *)(uintptr_t)(base + off) = 0u;
            uint32_t q = base + off + 4u;
            uint32_t v = ext_0820e48e(q, 0u, 0xA0u, off + 4u);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)(base + off) + 164)
                = 0u;
            return v;
        }
        p += 0xACu;
    }
    return base;
}
