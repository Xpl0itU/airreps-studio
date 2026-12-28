/*
 * app_indexed_byte_low_nibble_update__08243124 -- S865 stock function at 0x08243124.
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

uint32_t ext_08242f58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08242f66(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t indexed_byte_low_nibble_update__08243124(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    *(volatile uint32_t *)(fbuf + 4) = a1;
    uint32_t slot = (uint32_t)(uintptr_t)(fbuf + 4);
    uint32_t v = ext_08242f58(a0, 0x11u, slot, 1u);
    if (v != 0) return v;
    uint32_t nb = (fbuf[4] & ~0x0Fu) | (a1 & 0x0Fu);
    fbuf[4] = (uint8_t)nb;
    return ext_08242f66(a0, 0x11u, slot, 1u);
}
