/*
 * get_buffer_write_header__082abfb8 -- S865 stock function at 0x082abfb8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the allocation,
 * or 0 when it fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_write_header__082abfb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08309bb0(0x00000012u, 0x00000002u, a2, a3);
    if (v == 0)
        return 0;
    *(volatile uint16_t *)(uintptr_t)v = (uint16_t)0x0000000Cu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 12) = (uint8_t)0x08u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 13) = (uint8_t)0x04u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 14) = (uint8_t)a0;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 15) = (uint16_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 17) = (uint8_t)a2;
    return v;
}
