/*
 * app_fn_083441E4 -- S865 stock function at 0x083441e4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The loop runs eight times
 * (the render's counter reaches zero on the ninth head);
 * each set bit in the shifting word copies the current
 * pair of source words to dst + 12 / dst + 16, the
 * render's ITTTT arms. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083441e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t dst = 0xE000ED90u;
    uint32_t bits = *(volatile uint32_t *)(uintptr_t)0x040245DCu;
    uint32_t p = 0x040245E0u;
    for (uint32_t n = 9; n - 1 != 0;) {
        n -= 1;
        if ((bits & 1u) != 0) {
            uint32_t w1 = *(volatile uint32_t *)(uintptr_t)p;
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 12) = w1;
            uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                  + 4);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 16) = w2;
        }
        bits >>= 1;
        p += 8u;
    }
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x040245D8u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) = w;
    return a0;
}
