/*
 * app_fn_082096C0 -- S865 stock function at 0x082096c0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The nonzero path ends in a tail call
 * whose result is returned directly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08274d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082096c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    ext_08309260(0x08338CA4u, 0x0606BA01u, 0u, a3);
    uint32_t v = ext_08274d3c(0u, 0x00000001u, 0u, a3);
    if (v == 0)
        return 0;
    return ext_08309260(0x08338CA4u, 0x0606BA49u, 0x00000001u, v);
}
