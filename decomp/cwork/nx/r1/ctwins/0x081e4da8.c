/*
 * app_fn_081E4DA8 -- S865 stock function at 0x081e4da8.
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

uint32_t ext_081e2974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e4da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t d = a0 - 8u;
    uint32_t v = a0 & 0xFFu;
    uint32_t ret;
    uint32_t tag;
    if (d > 1u) {
        ret = ext_081e2974(v, 0x0831181Au, a1, a2);
        tag = 0x0601A243u;
    } else {
        ret = ext_081e2974(v, 0x0831181Au, a1, 0u);
        tag = 0x0601A201u;
    }
    if (ret == 0) return 0u;
    return tag + 0x40u;
}
