/*
 * app_fn_0825B18A -- S865 stock function at 0x0825b18a.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825a3ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825a3ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825b18a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t lo = a0 & 0x0Fu;
    uint32_t hi = a0 >> 4;
    uint32_t arg = (hi == 0) ? 2u : (hi == 2u) ? 0u : 1u;
    uint32_t v = ext_0825a3ec(0u, arg, a2, a3);
    if (lo > 2u)
        return v;
    return ext_0825a3ac(0u, lo, a2, a3);
}
