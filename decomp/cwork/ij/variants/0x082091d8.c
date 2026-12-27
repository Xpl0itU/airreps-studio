/*
 * app_fn_082091D8 -- S865 stock function at 0x082091D8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; the call
 * sequence below is transcribed block by block. The render
 * overwrites the last call's result with 0 before
 * returning, so the function returns 0 on every path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08208720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082091d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t w = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t v = ext_08208720(w, a1, a2, a3);
    uint32_t w2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 1);
    ext_08309260(0x083392FCu, 0x0606B29Cu, 1u, w2);
    if (v != 0)
        ext_08209174(v, 0x0606B29Cu, 1u, w2);
    return 0;
}
