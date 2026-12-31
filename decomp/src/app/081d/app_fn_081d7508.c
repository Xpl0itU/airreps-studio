/*
 * app_fn_081D7508 -- S865 stock function at 0x081d7508.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The four ITT pairs are the
 * render's sh_lsl sign tests, i.e. bits 0..3 of a1, each
 * gating one byte store. The tail computation has no
 * observable effect. Returns 0x21.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d7508(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t G = 0x14209F80u;
    if ((a1 & 1u) != 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 72) = (uint8_t)a0;
    if ((a1 & 2u) != 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 120) = (uint8_t)a0;
    if ((a1 & 4u) != 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 168) = (uint8_t)a0;
    if ((a1 & 8u) != 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 216) = (uint8_t)a0;
    /* OC Phase 1 (NX R1 F2): stock ends in an unconditional
     * tail branch to 0x081d9428 with r0 = 0x21, r1 = 0,
     * r2 = a0 | (a1 << 16) (the orr at 0x081d7532), r3 = 0;
     * restore it and return the callee's result. */
    return ext_081d9428(0x21u, 0u, a0 | (a1 << 16), 0u);
}
