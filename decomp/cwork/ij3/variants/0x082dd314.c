/*
 * app_fn_082DD314 -- S865 stock function at 0x082dd314.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render stores each
 * computed byte to its frame slot before the log call, but
 * no frame pointer escapes, so the frame is dropped and
 * the loads are kept in the render's order. Phase 1 walks
 * three records downwards from index 4 (the head decrement
 * exits at 0), phase 2 walks four records upwards; the
 * return value is the last log call's result, or a0 when
 * no log call ran.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dd314(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t ret = a0;
    uint32_t p = 0x040281FCu;
    for (uint32_t i = 4; ((i - 1u) & 0xFFu) != 0;) {
        i = (i - 1u) & 0xFFu;
        uint32_t b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 9);
        if ((b9 & 9u) != 0) {
            uint32_t w20 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                  + 20);
            if (w20 != 0) {
                uint32_t w24 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                                                      p + 24);
                if (w24 != 0) {
                    uint32_t bit = (*(volatile uint8_t *)((uint8_t *)
                                                          (uintptr_t)w20
                                                          + 8) >> 1) & 1u;
                    uint32_t addr = 6u * bit + p;
                    (void)*(volatile int8_t *)((uint8_t *)(uintptr_t)addr
                                               + 272);
                    ret = ext_081fd344(1u, 0x060CF3DDu, 2u,
                                       *(volatile uint32_t *)(uintptr_t)
                                       w24);
                }
            }
        }
        p += 0x170u;
    }
    p = 0x04026C30u;
    for (uint32_t i = 0; i < 4; i++) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2948);
        if (b != 0) {
            uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p
                                                + 3512);
            if (w != 0) {
                uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)w
                                                    + 2);
                if (bb == 1) {
                    uint32_t p3160 = *(volatile uint32_t *)((uint8_t *)
                                                            (uintptr_t)p
                                                            + 3160);
                    uint32_t p3164 = *(volatile uint32_t *)((uint8_t *)
                                                            (uintptr_t)p
                                                            + 3164);
                    uint32_t bit = (*(volatile uint8_t *)((uint8_t *)
                                                          (uintptr_t)p3160
                                                          + 8) >> 1) & 1u;
                    uint32_t addr = 6u * bit + 0x24Cu * i + p;
                    (void)*(volatile int8_t *)((uint8_t *)(uintptr_t)addr
                                               + 3258);
                    ret = ext_081fd344(1u, 0x060CF41Au, 2u,
                                       *(volatile uint32_t *)(uintptr_t)
                                       p3164);
                }
            }
        }
        p += 0x24Cu;
    }
    return ret;
}
