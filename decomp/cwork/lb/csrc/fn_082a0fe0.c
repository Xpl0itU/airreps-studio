/*
 * app_fn_082A0FE0 -- S865 stock function at 0x082a0fe0.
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

uint32_t ext_082a0c7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a0fe0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t p = a0 + h;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p - 3);
    uint32_t v = ext_082d0ab0(b, a1, a2, p);
    uint32_t w = ext_082d2fdc(0x13u, v + 0x2B0u, a2, p);
    if (w != 0) {
        ext_082a0c7a(a0, 0x13u, 0x24u, p);
        return 0u;
    }
    uint32_t flag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 658);
    if (flag != 0) {
        ext_082a0c7a(a0, 0x13u, 0x24u, flag);
        return 0u;
    }
    uint32_t h2 = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 5);
    uint32_t t = *(volatile uint8_t *)((uint8_t *)(uintptr_t)h2 + a0) & 1u;
    if (bb == t) {
        ext_082a0c7a(a0, 0x13u, 0x1Eu, t);
        return 0u;
    }
    ext_082d0d90(v, 9u, a0, t);
    return 0u;
}
