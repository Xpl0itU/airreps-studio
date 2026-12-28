/*
 * app_fn_082DFC2C -- S865 stock function at 0x082dfc2c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * and its address arithmetic (a0 + a3, 0x1B4 * 0 +
 * 0x04025B98) feeds no observable, so no frame is
 * retained. With a nonzero a3 it runs the submit chain
 * ext_081fd344 / ext_0830a070 / ext_08309150 with id
 * 0x060D1025, then always runs the same chain with id
 * 0x060D1078 and tag 0x1B4, returning the last result.
 * Entry a0/a1/a2 feed no observable.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dfc2c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint32_t v = 0;
    if (arg3 != 0) {
        v = ext_081fd344(1, 0x060D1025u, 1, arg3);
        v = ext_0830a070(v, 0x060D1025u, 1, arg3);
        v = ext_08309150(v, 0x060D1025u, 1, arg3);
    }
    v = ext_081fd344(1, 0x060D1078u, 1, 0x1B4u);
    v = ext_0830a070(v, 0x060D1078u, 1, 0x1B4u);
    v = ext_08309150(v, 0x060D1078u, 1, 0x1B4u);
    return v;
}
