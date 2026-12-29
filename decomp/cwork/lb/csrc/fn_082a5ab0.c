/*
 * app_fn_082A5AB0 -- S865 stock function at 0x082a5ab0.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a5ab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t v = ext_082abdb2(0x0C18u, 1u, a2, a3);
    if (v == 0) return 1u;
    uint32_t base = a0 + h;
    uint32_t w = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 3);
    uint32_t r2v, r3v;
    if (w != 0) {
        *(volatile uint16_t *)(uintptr_t)(0x142422A4u + 12u) = (uint16_t)w;
        r2v = 0x142422A4u;
        r3v = w;
    } else {
        uint32_t dst = v + *(volatile uint16_t *)(uintptr_t)v;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 5) = 0x12u;
        r2v = 0x12u;
        r3v = dst;
    }
    ext_08309150(a0, 1u, r2v, r3v);
    ext_082abc2c(v, 1u, r2v, r3v);
    return 0u;
}
