/*
 * app_fn_0826378C -- S865 stock function at 0x0826378c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are argument/byte saves that are never read back, and no
 * frame pointer escapes, so the frame is dropped. On the
 * a2 == 1 path every arm returns the first call's result;
 * the byte load the render performs when a1 == 0x40 is
 * kept as a volatile load.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082630c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826378c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    const uint32_t G5 = 0x142404B0u;
    const uint32_t G8 = 0x142404AFu;
    (void)*(volatile uint8_t *)(uintptr_t)G5;
    (void)*(volatile uint8_t *)(uintptr_t)G8;
    uint32_t ret = ext_08309260(0x08338C18u, 0x060C004Cu, 5u, a1);
    if (a2 == 1) {
        if (a1 == 0x40u) {
            uint32_t f = *(volatile uint8_t *)(uintptr_t)G8;
            if (f == 1u)
                return ext_08263764(ret, 0x060C004Cu, 5u, f);
        }
        return ret;
    }
    if (a2 == 2) {
        uint32_t b5 = *(volatile uint8_t *)(uintptr_t)G5;
        if (b5 != 0 && ((a3 != 0 && a1 == 0x40u)
                        || (a3 == 0 && a1 == 0x20u))) {
            uint32_t t = ext_08309260(0x08338C18u, 0x060C00C4u, 1u, a1);
            ret = ext_082630c0(t, 0x060C00C4u, 1u, a1);
        }
        *(volatile uint8_t *)(uintptr_t)G5 = 0u;
    }
    return ret;
}
