/*
 * mask_low_two_bits__081ed070 -- S865 stock function at 0x081ed070.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The sh_lsl sign test is bit
 * 0 of a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t mask_low_two_bits__081ed070(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    ext_08309260(0x083393DCu, 0x060215B9u, 1u, a0);
    uint32_t m = a0 & 3u;
    if (m == 3u)
        return 3;
    if ((a0 & 1u) != 0)
        return 1;
    return a0 & 2u;
}
