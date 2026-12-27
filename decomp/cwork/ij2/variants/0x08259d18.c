/*
 * app_fn_08259D18 -- S865 stock function at 0x08259d18.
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

uint32_t ext_082505b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08259d18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t fbuf[16];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 16; zp++) *zp = 0;
    uint32_t base = (uint32_t)(uintptr_t)fbuf;
    if (ext_08263b0c(a0, a1, a2, a3) == 0) return 0u;
    if (ext_082505b8(base + 8u, a1, a2, a3) == 0) return 0u;
    if (ext_08259bc0(base + 8u, base + 7u, a2, a3) == 0) return 0u;
    uint32_t b = fbuf[7];
    if (a0 != 0) *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)b;
    if (b > 2u) return 0u;
    return *(volatile uint8_t *)(uintptr_t)(0x1423B25Eu + 0x12u * b + 16u);
}
