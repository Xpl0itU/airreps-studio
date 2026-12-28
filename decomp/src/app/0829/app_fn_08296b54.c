/*
 * app_fn_08296B54 -- S865 stock function at 0x08296b54.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The first log call is gated
 * on a0 > 1 unsigned, as the render's (a0 - 1) flags flow.
 * The tail stores run only when the lookup returned
 * non-zero and a0 == 1, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08296b54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 > 1u)
        ext_081fc7fc(0u, 0x060E343Au + 0x56u, 0x060E343Au, 0x33u);
    uint32_t a1p = a1 + 0x13u;
    uint32_t t = ext_082822e4(a0, a1p, 0x0832E66Eu, 0x36u);
    if (t == 0) {
        ext_081fc33c(0x0830F84Du, 0x06050B7Bu, 0u, 0x36u);
        return 0;
    }
    if (a0 == 1u) {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)t + 4) = (uint16_t)a1p;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 16) = (uint8_t)a0;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 6) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 7) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 17) = (uint8_t)a0;
    }
    return t;
}
