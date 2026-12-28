/*
 * app_fn_08254A44 -- S865 stock function at 0x08254a44.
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

uint32_t ext_08218f24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235a94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08254a44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    ext_08309e10(0x08339008u, 0x060AFB4Fu, 1u, a0);
    ext_08218f24(a0, 0x060AFB4Fu, 1u, a0);
    uint32_t v = ext_08235a94(a0, 0x060AFB4Fu, 1u, a0);
    ext_08253258(a0, 0x060AFB4Fu, 1u, a0);
    uint32_t r = (v != 0) ? 1u : 0u;
    return 0u - r;
}
