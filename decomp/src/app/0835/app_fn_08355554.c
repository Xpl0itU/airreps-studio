/*
 * app_fn_08355554 -- S865 stock function at 0x08355554.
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

uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e14c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08355554(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    const uint32_t g = 0x0402445Cu;
    const uint32_t mb = 0xB0010000u;
    uint32_t idx = *(volatile uint8_t *)(uintptr_t)g;
    uint32_t v = ext_0834baf4(9u, a1, a2, a3);
    uint32_t rec = 0x1B4u * idx + 0x04025B98u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 1404);
    *(volatile uint32_t *)(uintptr_t)(mb + 388u) = w;
    v = ext_0835e14c(v, a1, a2, w);
    uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 1412);
    v = ext_0835e598(w2 + 0x48u, a1, a2, w);
    uint32_t b925 = *(volatile uint8_t *)(uintptr_t)(0x04025B98u + 925u);
    *(volatile uint8_t *)(uintptr_t)(mb + 1297u) = (uint8_t)b925;
    *(volatile uint8_t *)(uintptr_t)(mb + 1296u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(mb + 416u) = 0xEB31u;
    *(volatile uint8_t *)(uintptr_t)(mb + 420u) = 1u;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 1676);
    v = ext_08365b34(h, a1, a2, 1u);
    v = ext_0835e52c(v, a1, a2, 1u);
    *(volatile uint32_t *)(uintptr_t)0x14245CB0u = v;
    *(volatile uint32_t *)(uintptr_t)(g + 28u) = 6u;
    *(volatile uint32_t *)(uintptr_t)(g + 20u) = 0x04012BBDu;
    return v;
}
