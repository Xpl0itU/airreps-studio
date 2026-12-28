/*
 * app_fn_082476BC -- S865 stock function at 0x082476bc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The remainder is the
 * render's signed-division helper with divisor 0x18 (its
 * zero and overflow guards cannot fire). The loop runs
 * 24 times (0x90 bytes in 6-byte steps) and returns the
 * byte at G + 147, 0x18 on this path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082476bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x1423AD10u;
    uint32_t b147 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 147);
    if (b147 != 0x18u)
        return 0;
    uint32_t b146 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 146);
    uint32_t n = b146 + 0x17u;
    uint32_t dst = a0 + 0x90u;
    while (dst != a0) {
        uint32_t rem = (uint32_t)((int32_t)n % (int32_t)b147) & 0xFFu;
        uint32_t src = G + 6u * rem;
        n -= 1u;
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src
                                            + 2);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst - 6) = w;
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src
                                            + 6);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst - 2) =
            (uint16_t)h;
        dst -= 6u;
    }
    return b147;
}
