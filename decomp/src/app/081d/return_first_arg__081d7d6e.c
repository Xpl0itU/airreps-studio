/*
 * return_first_arg__081d7d6e -- S865 stock function at 0x081D7D6E.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render, whose whole body is a
 * dead load of the constant 3 into a caller-saved register
 * followed by the return of a0. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t return_first_arg__081d7d6e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    return a0;
}
