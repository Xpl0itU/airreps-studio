/*
 * app_fn_0825644C -- S865 stock function at 0x0825644c.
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

uint32_t ext_08256e98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257204(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082578a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082578e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825644c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t v = ext_08256e98(a0, a1, a2, a3);
    if (v != 0) return ext_08257204(v, a1, v, a3);
    uint32_t t = ext_08309260(0x08338F98u, 0x060B1F8Cu, 0u, a3);
    ext_082578a8(t, 0x060B1F8Cu, 0u, a3);
    ext_082578e0(1u, 0x060B1F8Cu, 0u, a3);
    return 1u;
}
