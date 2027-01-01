/*
 * app_fn_0829BDA2 -- S865 stock function at 0x0829bda2.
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

uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb550(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829bda2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    ext_0829b5ce(b4, 1u, a1, a3);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + h) = 0x11u;
    uint32_t q = a1 + h;
    uint32_t v = ext_082bb550(a0, 0u, 0x11u, h);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 4) = v;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 8)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 88);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 10)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 90);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 12)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 92);
    /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.3): stock's sole exit
     * tail-calls the finaliser 0x82d11a0 (mov r0, r4;
     * movs r1, #0; pop.w; b.w @0x0829bdde); with count 0 the
     * finaliser still writes its two bytes and calls
     * 0x8308dd0, returning that result — not a1. The target
     * reads r0/r1 only; r2/r3 are dead there. */
    return ext_082d11a0(a1, 0u, a2, a3);
}
