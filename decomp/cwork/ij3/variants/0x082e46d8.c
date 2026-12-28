/*
 * app_fn_082E46D8 -- S865 stock function at 0x082e46d8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The b2 > 3 exit returns
 * without the store at a0 + 5, as rendered; the deep
 * path's stored value is the unsigned (x - y < z) test,
 * with r3 still holding b2 (0) on the false arm.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e46d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t out = 1;
    if (b2 != 0) {
        if (b2 > 3u)
            return a0;
    } else {
        uint32_t b6 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
        if (b6 > 1u) {
            uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0
                                                + 68);
            uint32_t q = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                + 568);
            uint32_t x = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                + 120);
            uint32_t y = *(volatile uint32_t *)((uint8_t *)(uintptr_t)q
                                                + 120);
            uint32_t z = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                + 92);
            out = (x - y < z) ? 1u : 0u;
        }
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) = (uint8_t)out;
    return a0;
}
