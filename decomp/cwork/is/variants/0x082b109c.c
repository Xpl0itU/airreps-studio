/*
 * state_byte_transition__082b109c -- S865 stock function at 0x082b109c.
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

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b0938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t state_byte_transition__082b109c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    if (b == 0) {
        (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 5);
        ext_082d31c8(g + 0x20Cu, a0, 2u, 0x22u);
        *(volatile uint8_t *)(uintptr_t)a0 = 1u;
        return 1;
    }
    if (b == 1u) {
        uint32_t w = *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 158);
        uint32_t sel = (w == 0) ? 0x1Au : 0u;
        uint32_t t = ext_082b0938(sel, g, a2, w);
        return (t != 0) ? 0u : 2u;
    }
    ext_08267dd4(0x0832E881u, 0x0832FA22u, 0x57Bu, b);
    return 1;
}
