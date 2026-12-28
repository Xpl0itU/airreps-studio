/*
 * app_fn_08219BF4 -- S865 stock function at 0x08219bf4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slots are dead (stored but
 * never read back, and the frame address never escapes),
 * so no frame is retained.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08219bf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t v = ext_082186b8(0x00000002u, a0, a2, a3);
    uint32_t out = 0;
    if (v != 0) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 20);
        if ((int32_t)(w << 0x1Au) < 0) {
            out = 1u;
        } else {
            uint32_t byte = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14233170u + 408);
            out = (byte >> 5) & 0x00000001u;
        }
    }
    ext_08309260(0x08339484u, 0x0607CFBEu, 0x00000003u, v);
    return out;
}
