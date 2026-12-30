/*
 * app_fn_081DDC9C -- S865 stock function at 0x081ddc9c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The guards return 0xFFFFFFFF; the
 * return value otherwise is the middle callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de2f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dea30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ddc9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 2 || a1 == 0)
        return 0xFFFFFFFFu;
    ext_081de2f4(0u, 0x00000001u, a2, a3);
    uint32_t v = ext_081dea30(a0, 0u, a1, a3);
    ext_081de2f4(0u, 0u, a1, a3);
    return v;
}
