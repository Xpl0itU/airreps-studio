/*
 * header_check_map_byte_outputs__082383c8 -- S865 stock function at 0x082383c8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used), so no frame is retained.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t header_check_map_byte_outputs__082383c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if ((w & ~0x00FF0000u) != 0x01003E80u)
        return ~0x00000002u;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    uint32_t out;
    if (b == 0x20u)
        out = 0x50u;
    else if (b == 0x40u)
        out = 0xA0u;
    else if (b == 0x10u)
        out = 0x28u;
    else
        return ~0x00000002u;
    *(volatile uint32_t *)(uintptr_t)a2 = out;
    *(volatile uint32_t *)(uintptr_t)a1 = 0x00000280u;
    return 0;
}
