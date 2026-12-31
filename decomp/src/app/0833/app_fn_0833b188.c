/*
 * app_fn_0833B188 -- S865 stock function at 0x0833b188.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame cells only restate the entry
 * arguments (and one stack-argument load whose
 * value is stored and never read); they are dropped
 * as scaffolding.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833a40c(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833a504(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fef0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833b188(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                     uint32_t a4)
{
    uint32_t v1 = ext_0833a504(a0, a1, a2, a3);
    /* Task OY-B: re-applied OC P1D fix (was reverted) — stock
       forwards its incoming arg5 halfword to 0x0833a40c, then
       tail-calls thunk 0x0833fef0 with v1. */
    ext_0833a40c(a0, a1, a2, a3, (uint16_t)a4);
    return ext_0833fef0(v1, a1, a2, a3);
}
