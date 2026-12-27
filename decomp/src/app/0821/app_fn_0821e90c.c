/*
 * app_fn_0821E90C -- S865 stock function at 0x0821e90c.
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

uint32_t ext_0821e638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ebec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821e90c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    ext_08309260(0x08338C88u, 0x06081E80u, 0u, a3);
    ext_0821e638(0u, a0, 0u, a3);
    uint32_t v = ext_083056a8(0x14233A44u, a0, 6u, a3);
    if (v != 0) {
        ext_0821ec18(v, a0, 6u, a3);
        uint32_t w = ext_08309de0(0x14233A44u, a0, 6u, a3);
        ext_0821ec48(w, a0, 6u, a3);
        ext_0821ebec(0u, a0, 6u, a3);
    }
    ext_0821ec58(0u, 0u, 6u, a3);
    uint32_t t = ext_082219dc(a0, 0u, 6u, a3);
    ext_08221b9c(t, 0u, 6u, a3);
    return ext_0821ec58(0xCu, 0u, 6u, a3);
}
