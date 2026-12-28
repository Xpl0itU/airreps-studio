/*
 * find_set_bit_from_index__08290f52 -- S865 stock function at 0x08290f52.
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

uint32_t find_set_bit_from_index__08290f52(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t n = a1 - 1u;
    if (a2 == 0) {
        uint32_t k = n;
        for (;;) {
            if ((int32_t)k < 0) return 0;
            uint32_t t = 1u << (k & 0xFFu);
            if ((t & a0) != 0) return t;
            k -= 1u;
        }
    }
    for (uint32_t k = 0;; k++) {
        if ((int32_t)k > (int32_t)n) return 0;
        uint32_t t = 1u << (k & 0xFFu);
        if ((t & a0) != 0) return t;
    }
}
