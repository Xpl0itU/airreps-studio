/*
 * range_check_or_report__081df6e0 -- S865 stock function at 0x081df6e0.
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

uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t range_check_or_report__081df6e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 <= 0x6Bu && a1 <= 0x15u) return a0;
    ext_08309e10(0x08339318u, 0x06011EE8u, 2u, a0);
    return 0x06011F28u + 0x40u;
}
