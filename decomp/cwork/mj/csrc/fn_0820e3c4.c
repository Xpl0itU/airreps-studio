/*
 * app_fn_0820E3C4 -- S865 stock function at 0x0820e3c4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves, so the frame is dropped. On the
 * a0 <= 2 path the render zeroes its value register before
 * the final call and store, as transcribed.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821bc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820e3c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t H = 0x14232D00u;
    const uint32_t B = 0x14232D02u;
    if (a0 == 2) {
        uint32_t b = *(volatile uint8_t *)(uintptr_t)B;
        *(volatile uint8_t *)(uintptr_t)B = (uint8_t)(b | 1u);
    } else if (a0 <= 1) {
        uint32_t b = *(volatile uint8_t *)(uintptr_t)B;
        *(volatile uint8_t *)(uintptr_t)B = (uint8_t)(b & ~1u);
    }
    uint32_t h = *(volatile uint16_t *)(uintptr_t)H;
    ext_08309260(0x08339484u, 0x06071D94u, 2u, h);
    uint32_t val = a0;
    uint32_t last = h;
    if (a0 <= 2) {
        val = 0;
        last = *(volatile uint16_t *)(uintptr_t)H;
        ext_08309260(0x08339484u, 0x06071DD7u, 2u, last);
    }
    uint32_t t = ext_0821bc78(1u, val, 2u, last);
    *(volatile uint16_t *)(uintptr_t)H = (uint16_t)val;
    return t;
}
