/*
 * app_fn_0826F5B0 -- S865 stock function at 0x0826f5b0.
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

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826f5b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    *(uint16_t *)(fbuf + 0) = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(uint32_t *)(fbuf + 2) = a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 89) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 90) = 0u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 57);
    return ext_081fd558(w, 0u, (uint32_t)(uintptr_t)fbuf, 0u);
}
