/*
 * app_fn_0829D42C -- S865 stock function at 0x0829d42c.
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

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829d42c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t p = ext_0829b5b2(0xFFu, 3u, 0x1Au, a3);
    if (p == 0) return 0u;
    const uint32_t g = 0x14242404u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + h) = 0x2Au;
    uint32_t q = p + h;
    uint32_t b20 = *(volatile uint8_t *)(uintptr_t)(g + 20u);
    uint32_t b19 = *(volatile uint8_t *)(uintptr_t)(g + 19u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 1)
        = ((b19 | b20) != 0) ? 1u : 0u;
    uint32_t c19 = *(volatile uint8_t *)(uintptr_t)(g + 19u);
    uint32_t c20 = *(volatile uint8_t *)(uintptr_t)(g + 20u);
    if ((c19 | c20) != 0) {
        *(volatile uint8_t *)(uintptr_t)(g + 19u) = 0u;
        ext_08309de0(q + 2u, g + 0xEu, 5u, 0u);
    }
    uint32_t b118 = *(volatile uint8_t *)(uintptr_t)(g + 118u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 7) = (uint8_t)b118;
    if (b118 != 0) {
        *(volatile uint8_t *)(uintptr_t)(g + 118u) = 0u;
        ext_08309de0(q + 8u, 0x1424246Au, 0x10u, 0u);
    }
    return ext_082d11a0(p, 0u, 0u, 0u);
}
