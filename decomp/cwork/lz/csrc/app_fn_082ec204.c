/*
 * app_fn_082EC204 -- S865 stock function at 0x082ec204.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Pure arithmetic over the
 * word at a1: the render's shift/subtract sequence is the
 * absolute value (x - (x >> 31)) ^ ((int32)x >> 31), its
 * loop branches are the signed comparisons noted inline,
 * and its IT arm is the signed minimum. The function
 * returns a0 on every path; the only memory effect is the
 * final store back through a1 on the loop-exit path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ec204(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t x = *(volatile uint32_t *)(uintptr_t)a1;
    /* OC fix (NX R3 F10): every exit converges on
     * 0x082EC280 and tail-calls 0x082EB51C(a0, r4_out,
     * r4_out + r2_out, 15) at 0x082EC28A; its result is
     * the return on all paths. */
    if (x == 0)
        return ext_082eb51c(a0, 0u, a2, 15u);
    uint32_t sgn = x >> 31;
    int32_t asr = (int32_t)x >> 31;
    uint32_t ax = (x - sgn) ^ (uint32_t)asr;
    uint32_t p = 0x7F80u - a2 + 0x60u;
    uint32_t q = ((0x4000u - a3) * p) >> 15;
    uint32_t cnt = 1;
    while (q != 0) {
        if ((int32_t)cnt >= (int32_t)ax) {
            /* stock: r4 = ((sgn - 1) & (q + 1)) + a2;
             * r2 = q + 1; then the shared tail call with
             * r2 += r4. */
            uint32_t r4o = ((sgn - 1u) & (q + 1u)) + a2;
            return ext_082eb51c(a0, r4o, r4o + (q + 1u), 15u);
        }
        uint32_t q2 = q << 1;
        q = (a3 * q2) >> 15;
        a2 += q2 + 2u;
        cnt += 1u;
    }
    uint32_t u = (uint32_t)((int32_t)((0x8000u - a2) + sgn) >> 1) - 1u;
    uint32_t w = ax - cnt;
    if ((int32_t)u >= (int32_t)w)
        u = w;
    uint32_t r4 = (u << 1) - sgn + 1u + a2;
    uint32_t r2 = 0x8000u - r4;
    if (r2 >= 1u)
        r2 = 1u;
    uint32_t nv = cnt + u - sgn;
    *(volatile uint32_t *)(uintptr_t)a1 = (uint32_t)asr ^ nv;
    return ext_082eb51c(a0, r4, r4 + r2, 15u);
}
