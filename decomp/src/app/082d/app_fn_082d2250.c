/*
 * app_fn_082D2250 -- S865 stock function at 0x082d2250.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b1a5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b1a84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2b8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1d94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d20d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d2250(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_082b2b8c(a0, a1, a2, a3);
    uint32_t v = ext_082b1a84(0x14242C64u, a1, a2, a3);
    if (v == 0) {
        uint32_t bit = *(volatile uint8_t *)(uintptr_t)(0x14242404u + 844u);
        if (bit & 0x80u) {
            uint32_t t = ext_082b1a5c(a0, a1, a2, a3);
            uint32_t res;
            if (t == 1u) {
                uint32_t u = ext_082d2224(a0, a1, a2, a3);
                if (u != 0) res = ext_082d20d8(a0, a1, a2, a3);
                else res = ext_082d1d94(a0, t, a2, a3);
            } else {
                res = ext_082d1d94(a0, t, a2, a3);
            }
            if (res != 0) ext_082abc2c(res, a1, a2, a3);
        }
    }
    ext_08309150(a0, a1, a2, a3);
    return 0;
}
