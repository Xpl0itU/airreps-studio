/*
 * app_fn_082551BC -- S865 stock function at 0x082551bc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves (no frame pointer escapes), so the frame
 * is dropped. Both non-zero exits return the log call's
 * result, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08254b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082551bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t t = ext_08309260(0x08339008u, 0x060B042Cu, 3u, a0);
    if (a0 - 2u > 1u)
        return t;
    if (a1 != 0xBu)
        return t;
    return ext_08254b50(0u, 6u, a2, a0);
}
