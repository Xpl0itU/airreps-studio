/*
 * get_buffer_write_header__082abfe4 -- S865 stock function at 0x082abfe4.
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

uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_write_header__082abfe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08309bb0(0x11u, 2u, a2, a3);
    if (v == 0) return v;
    *(volatile uint16_t *)(uintptr_t)v = 0x0Cu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 12) = 9u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 13) = 3u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 14) = (uint8_t)a0;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 15) = (uint16_t)a1;
    return v;
}
