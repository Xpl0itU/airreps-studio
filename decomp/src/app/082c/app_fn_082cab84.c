/*
 * app_fn_082CAB84 -- S865 stock function at 0x082cab84.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The second halfword load is the
 * render's own reload after the first store (the two can
 * differ when the first store lands on the header), and
 * the call arguments keep the two sums distinct exactly
 * as the render leaves them. The return value is the
 * third argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cab0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cab84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t e1 = *(volatile uint16_t *)(uintptr_t)a2 + a2;
    *(volatile uint8_t *)(uintptr_t)e1 = (uint8_t)(a1 | ~0x00000001u);
    uint32_t e2 = *(volatile uint16_t *)(uintptr_t)a2 + a2;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e2 + 1) = (uint8_t)0x11u;
    ext_082cab0c(a0 + 0x00000091u, e1 + 2, e1, e2);
    return ext_082d11a0(a2, 1u, e1, e2);
}
