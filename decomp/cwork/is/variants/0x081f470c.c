/*
 * get_buffer_write_two_byte_header__081f470c -- S865 stock function at 0x081f470c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves (no frame pointer escapes), so the frame
 * is dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f45ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_write_two_byte_header__081f470c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = ext_081ed0f0(2u, a1, a2, a3);
    if (p == 0)
        return 1;
    *(volatile uint8_t *)(uintptr_t)p = (uint8_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1) = (uint8_t)a1;
    ext_08309260(0x083393DCu, 0x06024892u, 4u, a0);
    uint32_t u = ext_081f45ac(0x1Au, p, 4u, a0);
    if (u == 0)
        return 0;
    ext_081ed10c(p, p, 4u, a0);
    return u;
}
