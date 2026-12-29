/*
 * indexed_byte_bit7_update__08244bec -- S865 stock function at 0x08244bec.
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

uint32_t ext_0824701c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08247060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t indexed_byte_bit7_update__08244bec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t n = ((a0 + 0x10u) << 2) & 0xFFu;
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    uint32_t slot = (uint32_t)(uintptr_t)(fbuf + 4);
    ext_0824701c(n, slot, 1u, 0u);
    uint32_t b = fbuf[4];
    uint32_t nb = (b & ~0x80u) | ((a1 << 7) & 0x80u);
    fbuf[4] = (uint8_t)nb;
    return ext_08247060(n, slot, 1u, nb);
}
