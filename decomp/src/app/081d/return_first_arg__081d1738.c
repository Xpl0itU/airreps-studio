/*
 * return_first_arg__081d1738 -- S865 stock function at 0x081d1738.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's switch on the entry value only shuffles
 * caller-saved registers (r1/r2) per arm and returns the
 * entry value on every arm; no arm has an observable
 * effect, so the body is the return alone.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t return_first_arg__081d1738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    return a0;
}
