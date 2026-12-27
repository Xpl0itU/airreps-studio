/*
 * app_fn_08258C5C -- S865 stock function at 0x08258c5c.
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

uint32_t ext_0821abdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08258c5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    uint8_t fbuf[32];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 32; zp++) *zp = 0;
    uint32_t ret = ext_0821abdc((uint32_t)(uintptr_t)(fbuf + 12), a1, a2, 0u);
    if (ret == 0) {
        *(volatile uint8_t *)(uintptr_t)(0x1423B204u + 4u) = fbuf[23];
    }
    return ext_08309260(0x08339008u, 0x060B4A9Au, 2u, ret);
}
