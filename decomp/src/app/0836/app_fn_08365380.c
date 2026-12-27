/*
 * app_fn_08365380 -- S865 stock function at 0x08365380.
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

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08365380(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t base = 0x04025B98u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(base + 696u);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)(base + 740u);
    *(volatile uint32_t *)(uintptr_t)(base + 696u) = w | 0x00800000u;
    uint32_t h2 = *(volatile uint16_t *)(uintptr_t)p;
    uint32_t q = a0 + h;
    uint32_t pb = p + h2;
    uint32_t shifted = *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 1) << 1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)pb + 8) = shifted;
    uint32_t arg1v = q + 6u;
    uint32_t ret = ext_08342ba0(pb + 0xCu, arg1v, 0xAu, shifted);
    int32_t s = (int32_t)*(volatile int8_t *)(uintptr_t)(base + 340u);
    if (s >= 0) return ret;
    uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)pb + 8);
    *(volatile uint32_t *)(uintptr_t)(base + 656u) = w2;
    return ext_08342ba0(base + 0x284u, arg1v, 0xAu, w2);
}
