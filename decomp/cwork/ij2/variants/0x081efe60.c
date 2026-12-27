/*
 * app_fn_081EFE60 -- S865 stock function at 0x081efe60.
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

uint32_t ext_081efe20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081efe60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t fbuf[20];
    const uint8_t *tab = (const uint8_t *)(uintptr_t)0x0830A524u;
    for (int i = 0; i < 5; i++)
        *(uint32_t *)(fbuf + 4 * i)
            = *(const volatile uint32_t *)(tab + 4 * i);
    if (*(volatile uint32_t *)(uintptr_t)0x14230E48u == 0)
        *(volatile uint32_t *)(uintptr_t)0x14230E48u = 0x14230E2Eu;
    ext_081f4500(0x14230E4Cu, 0x081F0F91u, 0u, 0x14230E48u);
    *(volatile uint16_t *)(uintptr_t)0x14230E50u = 0xC8u;
    *(volatile uint16_t *)(uintptr_t)0x14230E2Cu = 0x15Eu;
    uint32_t base = (uint32_t)(uintptr_t)fbuf;
    uint32_t t = ext_081fa474(7u, base, 0x15Eu, 0x14230E2Cu);
    return ext_081efe20(t, base, 0x15Eu, 0x14230E2Cu);
}
