/*
 * app_fn_0836248C -- S865 stock function at 0x0836248c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slot only parks the link
 * value, which is used directly here; the 0x50000024
 * load in the prologue is the render's register-file
 * model and is transcribed verbatim as the source of the
 * 0x14246030 store. The return value is the first
 * argument, unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ee90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0836248c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    *(volatile uint32_t *)(uintptr_t)0x14246034u = 0x00000003u;
    *(volatile uint32_t *)(uintptr_t)0x14246030u =
        *(volatile uint32_t *)(uintptr_t)0x50000024u;
    uint32_t end = *(volatile uint16_t *)(uintptr_t)a0 + a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3) = (uint8_t)b;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 2) = (uint8_t)7u;
    /* OC fix (NX R3 F20): stock tail-calls 0x0835EE90
     * (a0, 7, copied byte, end) at 0x083624B0; its result
     * is the return. */
    return ext_0835ee90(a0, 7u, b, end);
}
