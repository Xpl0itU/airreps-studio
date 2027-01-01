/*
 * app_fn_0822BA44 -- S865 stock function at 0x0822ba44.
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

uint32_t ext_081ecc76(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b478(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b99c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b738(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822ba44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t saved;
    if (a2 != 0) {
        saved = 2u;
    } else {
        saved = ext_081ecc76(a0, a1, a2, a3);
    }
    uint32_t tag;
    if (ext_0822b478(a0, a1, a2, a3) != 0) {
        ext_0822b99c(a0, a1, a2, a3);
        tag = a0;
    } else {
        uint32_t b16 = *(volatile uint8_t *)(uintptr_t)(0x142353B4u + 16u);
        if (b16 == 0) {
            tag = 0x7Fu;
        } else {
            uint32_t b4 = *(volatile uint8_t *)(uintptr_t)(0x142353B4u + 4u);
            tag = b4 | 0x80u;
            ext_0822b99c(b4, a1, b16, 0x142353B4u);
        }
    }
    ext_08309260(0x08339024u, 0x06091672u, 2u, tag);
    /* P1-L5A: stock exits by tail call to 0x822b738 with
     * r0 = a0, r1 = saved, r2 = 2, r3 = tag (the target
     * reads r0/r1 only). */
    return ext_0822b738(a0, saved, 2u, tag);
}
