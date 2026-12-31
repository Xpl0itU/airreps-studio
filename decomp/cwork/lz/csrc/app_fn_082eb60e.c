/*
 * app_fn_082EB60E -- S865 stock function at 0x082EB60E.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; the two paths
 * below are transcribed block by block (the branch is the
 * render's signed compare of the first call's result
 * against 8; the mask the render computes after the second
 * call lands only in caller-saved registers and is never
 * stored, so it is not reproduced). Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082eb4f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082eb59e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082eb60e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t am1 = a2 - 1u;
    uint32_t v = ext_082eb394(am1, a1, a2, a3);
    if ((int32_t)v <= 8)
        return ext_082eb4f2(a0, a1, a1 + 1u, a2);
    uint32_t sh = v - 8u;
    uint32_t hi = a1 >> (sh & 0xFFu);
    uint32_t r = ext_082eb4f2(a0, hi, hi + 1u, (am1 >> (sh & 0xFFu)) + 1u);
    (void)r;
    /* OC fix (NX R3 F9): on the >8 path stock then forms
     * a1 & ((1<<sh)-1) (register-shift semantics: a shift
     * byte of 32 or more leaves a1 unmasked) and tail-calls
     * 0x082EB59E(a0, masked, sh, shifted_count_plus_1) at
     * 0x082EB64C; its result is the return. */
    uint32_t shb = sh & 0xFFu;
    uint32_t masked = shb >= 32u ? a1 : (a1 & ((1u << shb) - 1u));
    return ext_082eb59e(a0, masked, sh,
                        ((am1 >> (sh & 0xFFu)) + 1u));
}
