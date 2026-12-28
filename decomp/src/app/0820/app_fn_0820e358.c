/*
 * app_fn_0820E358 -- S865 stock function at 0x0820e358.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores on the shared
 * tail are dead (never read back, no address escapes),
 * so no frame is retained. The tail log call runs on
 * every path and the return value is the tracked result
 * in val.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218f24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082221a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820e358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t val = 0;
    if (a0 == 1) {
        val = ext_0820e828(0x00000001u, a1, a2, a3);
    } else if (a0 == 2) {
        uint32_t u = ext_082221a8(a0, a1, a2, a3);
        val = u;
        if (u != 0) {
            uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 8);
            ext_08309260(0x08339484u, 0x06071D0Eu, 0x00000001u, b);
            b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)val + 8);
            if (b == 0 || b == 3) {
                val = ext_08218f24(a1, 0x06071D0Eu, 0x00000001u, b);
            } else if (b == 1 || b == 4) {
                val = ext_0820e828(0x00000002u, a1, 0x00000001u, b);
            } else {
                val = 0;
            }
        }
    }
    ext_08309260(0x08339484u, 0x06071D4Cu, 0x00000003u, a0);
    return val;
}
