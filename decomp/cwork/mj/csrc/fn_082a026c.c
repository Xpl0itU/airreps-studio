/*
 * app_fn_082A026C -- S865 stock function at 0x082a026c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The null-lookup path returns 1; the
 * working path returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a026c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t end = *(volatile uint16_t *)(uintptr_t)a0 + a0;
    uint32_t u = ext_082d0ab0(
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3), a1, a2, end);
    uint32_t v = ext_082abd14(0x00000015u, 0x0000000Du, a2, end);
    if (v == 0)
        return 1;
    uint32_t e2 = *(volatile uint16_t *)(uintptr_t)v + v;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e2 + 2) = (uint8_t)0u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 680);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)e2 + 3) = (uint16_t)h;
    ext_08309de0(e2 + 5,
                 *(volatile uint16_t *)(uintptr_t)a0 + a0 + 2,
                 0x00000012u, e2);
    ext_081fd344(0u, 0x060C43CEu, 0u, e2);
    ext_082abc2c(v, 0x060C43CEu, 0u, e2);
    ext_08309150(a0, 0x060C43CEu, 0u, e2);
    return 0;
}
