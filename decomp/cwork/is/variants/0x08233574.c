/*
 * app_notify_twice_clear_global__08233574 -- S865 stock function at 0x08233574.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead, so
 * no frame is retained. The return value is the second
 * notify call's result, or 0 on the early paths.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t notify_twice_clear_global__08233574(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14235540u;
    if (g == 0)
        return 0;
    if (ext_0830a080(g, a1, a2, a3) == 0)
        return 0;
    ext_08309850(*(volatile uint32_t *)(uintptr_t)0x14235540u,
                 0x00000003u, 0u, 0u);
    uint32_t w = ext_08309850(*(volatile uint32_t *)(uintptr_t)0x14235540u,
                              0x00000005u, 0u, 0u);
    *(volatile uint32_t *)(uintptr_t)0x14235540u = 0u;
    return w;
}
