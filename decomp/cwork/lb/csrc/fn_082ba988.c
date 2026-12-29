/*
 * app_fn_082BA988 -- S865 stock function at 0x082ba988.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. A straight field shuffle in
 * the render's own order. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ba988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x14242DB2u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 11) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 371);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 7) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 367);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 9) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 369);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 362);
    *(volatile uint8_t *)(uintptr_t)G =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 360);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 361);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 3) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 363);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 5) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 365);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 19) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 379);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 15) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 375);
    return a0;
}
