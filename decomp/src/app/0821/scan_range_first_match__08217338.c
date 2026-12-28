/*
 * app_scan_range_first_match__08217338 -- S865 stock function at 0x08217338.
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

uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t scan_range_first_match__08217338(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t cur = a0;
    for (;;) {
        if (cur > a1) {
            ext_08309260(0x08339484u, 0x0607A28Eu, 1u, 0u);
            return 0;
        }
        uint32_t v = ext_081fcb20(cur, a1, a2, a3);
        if (v == 0) {
            ext_08309260(0x08339484u, 0x0607A28Eu, 1u, cur);
            return cur;
        }
        cur = cur + 1u;
    }
}
