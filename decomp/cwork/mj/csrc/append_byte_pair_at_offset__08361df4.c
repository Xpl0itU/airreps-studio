/*
 * append_byte_pair_at_offset__08361df4 -- S865 stock function at 0x08361df4.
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

uint32_t ext_0836240c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t append_byte_pair_at_offset__08361df4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint32_t p = ext_0836240c(0xFFu, 0u, 2u, a3);
    if (p == 0)
        return 0x0832E881u;
    uint32_t n = *(volatile uint16_t *)(uintptr_t)p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + n) = 0x18u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)(p + n) + 1) = (uint8_t)a0;
    return p;
}
