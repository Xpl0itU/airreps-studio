/*
 * app_fn_082511B4 -- S865 stock function at 0x082511b4.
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

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082511b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a1 != 0) {
        uint8_t fbuf[32];
        for (volatile uint8_t *zp = fbuf; zp < fbuf + 32; zp++) *zp = 0;
        *(uint16_t *)(fbuf + 20) = *(volatile uint16_t *)(uintptr_t)a0;
        ext_08255668(1u, 0x4Au, (uint32_t)(uintptr_t)(fbuf + 14), 2u);
    }
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    ext_08309260(0x08339008u, 0x060ABE6Du, 4u, b0);
    return ext_0824079c(0u, 4u, 1u, 0x4Au);
}
