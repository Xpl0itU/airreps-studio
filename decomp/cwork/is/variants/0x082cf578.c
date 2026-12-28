/*
 * get_buffer_fill_fields__082cf578 -- S865 stock function at 0x082cf578.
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

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_fill_fields__082cf578(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = ext_08309bb0(0x1Du, 1u, a2, a3);
    if (p == 0)
        return 0;
    ext_082665c0(p, 0u, 0x14u, a3);
    uint32_t packed = a3 | (a2 << 1);
    *(volatile uint16_t *)(uintptr_t)p = 0x1Cu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 16) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 26) = (uint8_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 27) = (uint8_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 0x1C) = (uint8_t)packed;
    ext_082d11a0(p, 1u, packed, 0x1Cu);
    return 1;
}
