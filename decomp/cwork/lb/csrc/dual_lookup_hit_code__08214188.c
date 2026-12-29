/*
 * app_dual_lookup_hit_code__08214188 -- S865 stock function at 0x08214188.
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

uint32_t ext_0820f224(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08214e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t dual_lookup_hit_code__08214188(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v1 = ext_082114b8(a0, a1, a2, a3);
    uint32_t v2 = ext_08214e18(a0, a1, a2, a3);
    int hit = 0;
    if (v1 != 0) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v1 + 164);
        if (ext_0820f224(w, a1, a2, a3) != 0) hit = 1;
    }
    if (!hit && v2 != 0) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v2 + 12);
        if (ext_0820f224(w, a1, a2, a3) != 0) hit = 1;
    }
    uint32_t code = hit ? 0x0Du : 0u;
    ext_08309260(0x08339484u, 0x0607729Du, 1u, code);
    return code;
}
