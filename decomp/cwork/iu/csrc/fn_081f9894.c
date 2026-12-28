/*
 * app_fn_081F9894 -- S865 stock function at 0x081f9894.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Each odd byte of the three pairs
 * flags its even partner with 0x80; the store order of
 * the first two flagged bytes swaps on the probe result,
 * exactly as the render's two arms leave them. The
 * return value is the final callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f9878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259824(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f9894(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_08259824(a0, a1, a2, a3);
    if (u == 0)
        return 0;
    uint32_t v = ext_08225ed0(u, a1, a2, a3);
    uint32_t c0 = *(volatile uint8_t *)(uintptr_t)u;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 1) != 0)
        c0 |= 0x00000080u;
    uint32_t c2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 2);
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 3) != 0)
        c2 |= 0x00000080u;
    uint32_t c4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 4);
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 5) != 0)
        c4 |= 0x00000080u;
    if (v == 0) {
        *(volatile uint8_t *)(uintptr_t)0x142313A8u = (uint8_t)c2;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142313A8u + 1) =
            (uint8_t)c0;
    } else {
        *(volatile uint8_t *)(uintptr_t)0x142313A8u = (uint8_t)c0;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142313A8u + 1) =
            (uint8_t)c2;
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142313A8u + 2) =
        (uint8_t)c4;
    uint32_t w = ext_081f9878(v, c4, c2, c0);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142313A8u + 3) =
        (uint8_t)w;
    return w;
}
