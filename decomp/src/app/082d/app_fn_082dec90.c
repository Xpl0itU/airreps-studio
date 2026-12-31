/*
 * app_fn_082DEC90 -- S865 stock function at 0x082dec90.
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

uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dec90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t p = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p - 2);
    uint32_t h1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 2);
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 4);
    uint32_t dst = 0x1B4u * b + 0x04025B98u;
    *(volatile uint16_t *)(uintptr_t)(dst + 1676u) = (uint16_t)h1;
    *(volatile uint16_t *)(uintptr_t)(dst + 1678u) = (uint16_t)h2;
    /* Task OY-B: re-applied OC P1D fix (was reverted) — stock
       ends with a tail call to thunk 0x08309200 (a0, 0, dst, h2). */
    return ext_08309200(a0, 0u, dst, h2);
}
