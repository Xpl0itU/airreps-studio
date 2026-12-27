/*
 * app_fn_08202FD0 -- S865 stock function at 0x08202fd0.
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

uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08202fd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    uint32_t v1 = ext_08221a30(a0, a1, a2, a3);
    uint32_t v2 = ext_083056a8(v1, (uint32_t)(uintptr_t)fbuf, 6u, a3);
    if (v2 != 0) return 0u;
    ext_08309260(0x08338C50u, 0x06062969u, v2, a3);
    return 1u;
}
