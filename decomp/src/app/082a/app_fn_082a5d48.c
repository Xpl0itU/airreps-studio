/*
 * app_fn_082A5D48 -- S865 stock function at 0x082A5D48.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's four ways into
 * its tail leave different values in the argument registers
 * of the last two calls (x1/x2/x3 below); the gate on the
 * way in is the low bit of the halfword at a0 + [a0] + 3,
 * tested through a shift into the sign bit. Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a5d48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t h0 = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t v = ext_082abdb2(0x0C1Eu, 1u, a2, a3);
    if (v == 0)
        return 1u;
    uint32_t p = a0 + h0;
    uint32_t h3 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 3);
    uint32_t x1 = h3 << 31;
    uint32_t x2, x3;
    int alt = 0;
    uint32_t h5 = 0;
    if ((h3 & 1u) == 0) {
        uint32_t t = (h3 - 0x12u) & 0xFFFFu;
        x1 = t;
        if (t <= 0xFEEu) {
            h5 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 5);
            x1 = h5;
            if (h5 > 0x10u && h3 >= h5)
                alt = 1;
        }
    }
    if (alt) {
        *(volatile uint16_t *)(uintptr_t)(0x142422A4u + 2u) = (uint16_t)h3;
        *(volatile uint16_t *)(uintptr_t)(0x142422A4u + 4u) = (uint16_t)h5;
        x2 = h3;
        x3 = h5;
    } else {
        uint32_t q = *(volatile uint16_t *)(uintptr_t)v + v;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 5) = 0x12u;
        x2 = 0x12u;
        x3 = q;
    }
    ext_08309150(a0, x1, x2, x3);
    ext_082abc2c(v, x1, x2, x3);
    return 0u;
}
