/*
 * broadcast_byte_six_strided_fields__0821e0c0 -- S865 stock function at 0x0821E0C0.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: the render's frame
 * save/restore of r4/lr and its register prelude are
 * scaffolding with no compared effect; the observable
 * behaviour is the call and the six byte stores below,
 * transcribed block by block. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t broadcast_byte_six_strided_fields__0821e0c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t ret = ext_08309260(0x08339484u, 0x060813C8u, 1u, a0);
    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x142339C8u;
    uint8_t b = (uint8_t)a0;
    p[5] = b;
    p[25] = b;
    p[45] = b;
    p[65] = b;
    p[85] = b;
    p[105] = b;
    return ret;
}
