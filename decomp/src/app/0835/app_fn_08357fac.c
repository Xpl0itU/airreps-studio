/*
 * app_fn_08357FAC -- S865 stock function at 0x08357FAC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's division is its
 * own conditional expression (divisor zero yields zero);
 * the gate near the end is the low bit of the byte at
 * [a2 + 16] + 7, tested through a shift into the sign bit.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08363d10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08357fac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t w128 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 128);
    uint32_t pp = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16);
    uint32_t prod = w128 * a1;
    uint32_t r5v;
    if (a1 == 0) {
        r5v = a1;
    } else {
        uint32_t h8 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8);
        uint32_t h6 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
        uint32_t t = (h8 - 1u) - h6 + prod;
        r5v = (h8 ? (t / h8) : 0u) & 0xFFFFu;
    }
    uint32_t w56 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 56);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 56)
        = (w56 - (prod << 2)) & ~0xF0000000u;
    uint32_t h10 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)pp + 10);
    uint32_t d = h10 - a1;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)pp + 10) = (uint16_t)d;
    uint32_t b7 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)pp + 7);
    if ((b7 & 1u) != 0) {
        uint32_t h6b = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
        uint32_t w56b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 56);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 56)
            = (w56b + (h6b << 2)) & ~0xF0000000u;
    } else {
        /* OC fix (NX R3 F25): stock's 4th argument here is
         * gate_byte << 31 (lsls r3, r3, #0x1f at
         * 0x08357FE2), which is exactly 0 on this
         * gate-clear path. */
        ext_0835e6c4(*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 1),
                     a2 + 0x38u, a2 + 0x38u, 0u);
    }
    ext_08366168(1u, 0x060CD8A2u, 1u,
                 *(volatile uint8_t *)(uintptr_t)a2);
    uint32_t h8b = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 128) = h8b;
    /* OC fix (NX R3 F16): the converged exit tail-calls
     * 0x08363D10(a2, r5v, log_call_r2, h8b) at
     * 0x0835800E; r2 at the tail is the log callee's
     * leftover, carried here as its pre-call value 1.
     * The tail callee's result is the return. */
    return ext_08363d10(a2, r5v, 1u, h8b);
}
