/*
 * app_fn_081D4768 -- S865 stock function at 0x081d4768.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame store of the result halfword
 * is register-save scaffolding (no pointer to the
 * frame escapes); it is dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d4768(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t d = (a0 - 0x9C4u) & 0xFFFFu;
    if (d > 0x79Eu) return 0x08339318u;
    uint32_t t = ext_081d4730(a0, a1, 0x79Eu, d);
    uint32_t v = ext_081d4bb8(t & 0xFFFFu, 0u, 0x3FFu, d);
    uint32_t w = v & 0xFFFFu;
    ext_081d1588(0x302u, 0x3FFu, 0u, w);
    return ext_08309260(0x08339318u, 0x06007F83u, 2u, a0);
}
