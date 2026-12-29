/*
 * table_lookup_by_key__082114b8 -- S865 stock function at 0x082114b8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t table_lookup_by_key__082114b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    if (a0 == 0)
        return 0;
    uint32_t p = 0x14232D58u;
    for (uint32_t i = 0;; i++, p += 0xACu) {
        if (i == 4) {
            ext_08309260(0x08339484u, 0x060756C2u, 0u, a3);
            return 0;
        }
        uint32_t b = *(volatile uint8_t *)(uintptr_t)p;
        if (b != 0 && ext_0820e4ae(p + 8u, a0, 6u, b) == 0)
            return 0x14232D58u + 0xACu * i;
    }
}
