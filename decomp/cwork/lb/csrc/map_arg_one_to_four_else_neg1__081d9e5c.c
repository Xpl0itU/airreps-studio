/*
 * map_arg_one_to_four_else_neg1__081d9e5c -- S865 stock function at 0x081d9e5c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: the IT-block arms
 * transcribed to the plain conditional they evaluate to.
 * The function returns 4 when its first argument is 1
 * and 0xFFFFFFFF otherwise; the other arguments and the
 * render's frame are unused.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t map_arg_one_to_four_else_neg1__081d9e5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    return (a0 == 1) ? 0x00000004u : 0xFFFFFFFFu;
}
