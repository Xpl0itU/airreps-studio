/*
 * app_fn_0833CAB0 -- S865 stock function at 0x0833cab0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ba48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c460(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c7e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833cab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1 = a1, c2 = a2, c3 = a3;
    uint32_t r = a0;
    if (a0 != 0) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1420B254;
        if (w != 0) {
            r = ext_083401c0(0x060148D7u + 0x3Au, 0x060148D7u, 0x517u, w);
            c1 = 0x060148D7u;
            c2 = 0x517u;
            c3 = w;
        }
        r = ext_0833c7e8(r, c1, c2, c3);
        r = ext_0833c460(a0, 0u, c2, c3);
        r = ext_0833ba48(r, 0u, c2, c3);
        if (r != 0)
            return r;
    }
    *(volatile uint32_t *)(uintptr_t)0xE000ED04 = 0x10000000u;
    return 0;
}
