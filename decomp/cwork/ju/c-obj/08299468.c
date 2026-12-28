/*
 * app_fn_08299468 -- S865 stock function at 0x08299468.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * A fixed register-programming sequence: every
 * Helpers are always_inline: an out-of-line
 * helper clone trips the chain's orphan-section
 * tripwire. Every
 * call's argument registers are the constants the
 * render leaves in them, with a2/a3 tracked where
 * the sequence overwrites them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a130(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a1a0(uint32_t, uint32_t, uint32_t, uint32_t);
static inline __attribute__((always_inline)) void c10(uint32_t v, uint32_t r, uint32_t r2, uint32_t r3)
{
    ext_08309c10(v, r, r2, r3);
}
static inline __attribute__((always_inline)) void wait5(uint32_t r3)
{
    uint32_t v;
    do {
        v = ext_0830a1a0(0x90u, 5u, 5u, r3);
    } while (v == 0);
}
static inline __attribute__((always_inline)) void a130(uint32_t v, uint32_t r3)
{
    ext_0830a130(v, 5u, 5u, r3);
}
uint32_t fn_08299468(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    c10(0x75u, 0xC2u, a2, a3);
    c10(0x7Du, 0x80u, a2, a3);
    c10(0x00u, 0x0Du, a2, a3);
    c10(0x64u, 0x04u, a2, a3);
    c10(0x11u, 0x26u, a2, a3);
    c10(0x12u, 0x28u, a2, a3);
    c10(0x13u, 0x01u, a2, a3);
    c10(0x14u, 0x70u, a2, a3);
    wait5(a3);
    a130(0x8Au, a3);
    a130(0x8Bu, a3);
    a130(0x8Cu, a3);
    c10(0x64u, 1u, 5u, a3);
    c10(0x11u, 0x25u, 5u, a3);
    c10(0x12u, 0x84u, 5u, a3);
    c10(0x14u, 0x70u, 5u, a3);
    wait5(a3);
    c10(0x64u, 3u, 5u, a3);
    c10(0x6Bu, 7u, 5u, a3);
    c10(0x66u, 1u, 5u, a3);
    ext_083093c0(0x66u, 1u, 0u, 3u);
    c10(0x14u, 0x70u, 0u, 3u);
    wait5(3u);
    a130(0x84u, 3u);
    a130(0x85u, 3u);
    a130(0x86u, 3u);
    a130(0x68u, 3u);
    c10(0x6Bu, 0x0Fu, 5u, 3u);
    c10(0x14u, 0x70u, 5u, 3u);
    wait5(3u);
    a130(0x84u, 3u);
    a130(0x85u, 3u);
    a130(0x86u, 3u);
    c10(0u, 0u, 5u, 3u);
    ext_083093c0(0x66u, 1u, 0u, 0u);
    c10(0x7Du, 0x54u, 0u, 0u);
    return ext_08309c10(0x75u, 0x81u, 0u, a3);
}
