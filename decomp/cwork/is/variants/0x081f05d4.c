/*
 * get_buffer_write_three_byte_header__081f05d4 -- S865 stock function at 0x081f05d4.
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

uint32_t ext_081ee06a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f424a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_write_three_byte_header__081f05d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081f424a(1u, 0x5Du, 0x1C03u, 3u);
    if (v == 0) return 4;
    *(volatile uint8_t *)(uintptr_t)v = (uint8_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 1) = 7u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 2) = (uint8_t)a1;
    uint32_t t = ext_081ee06a(v, a2, a3, 7u);
    if (t == 0) return t;
    ext_081f4288(v, a2, a3, 7u);
    return t;
}
