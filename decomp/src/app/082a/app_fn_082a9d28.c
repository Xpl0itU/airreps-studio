/*
 * app_fn_082A9D28 -- S865 stock function at 0x082a9d28.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b9894(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a9d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t v = ext_082abdb2(0x0000204Bu, 0x00000003u, a2, a3);
    if (v == 0)
        return 1;
    uint32_t e = v + *(volatile uint16_t *)(uintptr_t)v;
    uint32_t w = ext_082b9894(*(volatile uint8_t *)(uintptr_t)0x1420892Fu,
                              0x00000003u, a2, 0x1420892Fu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 7) = (uint8_t)w;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 6) = (uint8_t)0u;
    ext_08309150(a0, 0x00000003u, a2, 0x1420892Fu);
    ext_082abc2c(v, 0x00000003u, a2, 0x1420892Fu);
    return 0;
}
