/*
 * app_fn_081E95CC -- S865 stock function at 0x081E95CC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's second
 * ext_08309de0 call receives a pointer into its own frame
 * (the entry-argument area at frame + 992, offset +10)
 * whose bytes it has just written; the local array below
 * is the same construction (offsets from the array base).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e9544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e95cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (a0 == 0)
        return 0u;
    uint32_t b16 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16);
    if (b16 == 0)
        return 0u;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (b4 != 0x20u)
        return 0u;
    uint32_t p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    if (p12 == 0)
        return 0x03FFFFF1u;
    uint32_t g = 0x142304A0u;
    ext_08309de0(g, *(volatile uint32_t *)(uintptr_t)a0, 6u, b4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 16) = 1u;
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p12 + 2);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)g + 8) = (uint16_t)h2;
    uint32_t h0 = *(volatile uint16_t *)(uintptr_t)p12;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)g + 6) = (uint16_t)h0;
    uint32_t v2 = ext_08294370(*(volatile uint32_t *)(uintptr_t)a0,
                               h0 & 0xFFu, 6u, 1u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 12) = v2;
    uint32_t h8 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)g + 8);
    uint8_t abuf[24];
    for (volatile uint8_t *zp = abuf; zp < abuf + 24; zp++) *zp = 0;
    uint32_t abufaddr = (uint32_t)(uintptr_t)abuf;
    *(uint32_t *)(abuf + 8) = 0u;
    *(uint32_t *)(abuf + 12) = 0u;
    *(uint16_t *)(abuf + 8) = (uint16_t)h8;
    ext_08309de0(abufaddr + 10u, *(volatile uint32_t *)(uintptr_t)a0, 6u, h8);
    return ext_081e9544(0u, abufaddr + 4u, 6u, h8);
}
