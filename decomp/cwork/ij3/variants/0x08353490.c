/*
 * app_fn_08353490 -- S865 stock function at 0x08353490.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The bit tests are the sign
 * bits of the render's sh_lsl results, noted inline as the
 * operand bits they test. The second path's ITETE block is
 * transcribed as the two conditional computations it is.
 * The shared second argument is hw0 on the first route and
 * (hw1 << 18) on the others, as the render's r2 flows.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834714c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835eb1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08353490(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t M = 0xB0010000u;
    uint32_t hw0 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 1536);
    uint32_t c2 = hw0;
    uint32_t t = a0;
    int path_d = 0;
    if ((hw0 & 1u) != 0) {
        uint32_t hw1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)M
                                              + 1544);
        c2 = hw1 << 0x12u;
        if ((hw1 & 0x2000u) != 0)
            path_d = 1;
    }
    if (path_d) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)M + 468);
        if ((b << 0x1Du) != 0) {
            t = ext_0835eb1c(a0, a1, c2, b);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04025B98u + 88) =
                t;
            uint32_t w = *(volatile uint32_t *)(uintptr_t)0xB10001ACu;
            uint32_t v;
            if ((w & 0x4000u) == 0) {
                v = 0x7Fu;
            } else {
                uint32_t w2 = *(volatile uint32_t *)(uintptr_t)0xB1000024u;
                if ((w2 & 0x2000000u) != 0) {
                    uint32_t x = *(volatile uint32_t *)(uintptr_t)
                                 0xB1000030u;
                    v = (uint32_t)((int32_t)(x << 6) >> 24);
                } else {
                    uint32_t x = ((w2 >> 16) & 0x3FFu);
                    x = x + (x << 1);
                    v = (uint32_t)((int32_t)(x << 21) >> 24);
                }
            }
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 10) =
                (uint8_t)v;
            t = ext_0835ebb8(t, a1, c2, v);
        }
    } else {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)M + 468);
        if ((b << 0x1Du) != 0) {
            t = ext_0835eb1c(a0, a1, c2, b << 0x1Du);
            t = ext_0834714c(t, a1, c2, b << 0x1Du);
            uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)M
                                                + 468);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)M + 468) =
                (uint8_t)(b2 & 7u);
            t = ext_0835ebb8(t, a1, c2, b2 & 7u);
        }
    }
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0402445Cu
                                        + 32);
    return ext_08353340(0x04025B9Cu, w, c2, 0x0402445Cu);
}
