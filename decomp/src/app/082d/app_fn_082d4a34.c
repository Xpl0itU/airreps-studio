/*
 * app_fn_082D4A34 -- S865 stock function at 0x082d4a34.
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

uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d4a34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 4) = 0x13u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 6) = 0x1Eu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 7) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 8) = (uint8_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 9) = (uint8_t)a3;
    if (a3 != 0) {
        ext_08309de0(p + 0x0Au, a2 + 0x1D4u, 0x10u, a3);
        if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 548) != 0) {
            uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 547);
            uint32_t src = (b != 0) ? a2 + 0x21Bu : a2 + 0x180u;
            ext_08309de0(p + 0x1Au, src, 8u, b);
        }
    }
    /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.2): stock's sole exit
     * tail-calls the finaliser 0x82d11a0 (mov r0, r6;
     * movs r1, #6; pop.w; b.w @0x082d4a80), whose result —
     * not a0 — is the record's return. The target reads
     * r0/r1 only; r2/r3 are dead there. */
    return ext_082d11a0(a0, 6u, a2, a3);
}
