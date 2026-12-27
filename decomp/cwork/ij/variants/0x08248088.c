/*
 * app_fn_08248088 -- S865 stock function at 0x08248088.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores on
 * the a0 != 0 path are never passed anywhere or reloaded
 * and are not reproduced. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08248088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    ext_08309260(0x08339008u, 0x060A2A1Cu, 1u, a0);
    uint32_t v = ext_08240854(1u, 0x19u, 1u, a0);
    if (a0 == 0) {
        *(volatile uint32_t *)(uintptr_t)0x1423ADC0u = 0u;
        return v;
    }
    uint32_t t = ext_0824079c(0u, 4u, 1u, 0x19u);
    t = ext_08309ea0(t, 4u, 1u, 0x19u);
    uint32_t total = t + a0;
    *(volatile uint32_t *)(uintptr_t)0x1423ADC0u = total;
    return total;
}
