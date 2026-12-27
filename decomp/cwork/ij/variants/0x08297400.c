/*
 * app_fn_08297400 -- S865 stock function at 0x08297400.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. One register value has to be
 * tracked explicitly (x2 below): the render's gated middle
 * call overwrites the register the following two calls
 * then receive, so they get a1 if that call ran and a2 if
 * it did not. The gate address 0x14241A00 is the first
 * call's fourth argument only; the render loads the
 * constant 1 into that register for the byte store at the
 * buffer head, and every later call receives the 1. Proof
 * is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297334(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297400(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    if (*(volatile uint8_t *)(uintptr_t)0x14241A00u == 0)
        return a0;
    uint32_t buf = ext_08281af0(0u, a1 + 4u, a2, 0x14241A00u);
    *(volatile uint8_t *)(uintptr_t)buf = 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)buf + 1) = (uint16_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)buf + 3) = (uint8_t)a1;
    uint32_t x2 = a2;
    if (a1 != 0 && a2 != 0) {
        ext_08283798(buf + 4u, a2, a1, 1u);
        x2 = a1;
    }
    uint32_t v = ext_08297334(buf, a1 + 4u, x2, 1u);
    v = ext_0829688c(v, a1 + 4u, x2, 1u);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14241898u;
    v = ext_08281ea4(w + 4u, buf - 0x13u, 1u, 1u);
    v = ext_082968cc(v, buf - 0x13u, 1u, 1u);
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)0x14241898u;
    ext_08296a50(2u, w2, 1u, 1u);
    return 1u;
}
