/*
 * app_fn_082155EC -- S865 stock function at 0x082155ec.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slots are dead (stored but
 * never read back, and the frame address never escapes),
 * so no frame is retained.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08215484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082155ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    if (a0 == 0)
        ext_08267e20(0x06078934u + 0x00000046u, 0x06078934u, 0x00000152u, a3);
    uint32_t v = ext_08215484(0x000000FFu, a0, a2, a3);
    *(volatile uint8_t *)(uintptr_t)0x1423315Cu = (uint8_t)0x00000001u;
    ext_08309260(0x08339484u, 0x06078980u, 0x00000002u, v);
    return v;
}
