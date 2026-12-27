/*
 * app_fn_081FCF2C -- S865 stock function at 0x081fcf2c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The argument registers are tracked explicitly (r0v-r3v):
 * the final call's arguments are whatever the entry path
 * and the loop body last left in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fcf2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0v = a0, r1v = a1, r2v = a2, r3v = a3;
    if (a0 == 0) {
        if (a1 == 0) {
            r0v = ext_08267e20(0x06053C79u + 0x47u, 0x06053C79u, 0xE4u, a3);
            r1v = 0x06053C79u;
            r2v = 0xE4u;
        }
        uint32_t g = *(volatile uint32_t *)(uintptr_t)0x1420701Cu;
        r3v = 0x1420701Cu;
        if (g != 0) {
            uint32_t off = 0;
            while (off != 0xE0u) {
                uint32_t w = *(volatile uint32_t *)
                    ((uint8_t *)(uintptr_t)g + off);
                if (w != 0) {
                    uint32_t v = ext_081fcb74(r0v, r1v, r2v, w);
                    uint32_t src = g + off;
                    uint32_t dst = a1 + off;
                    *(volatile uint32_t *)(uintptr_t)dst
                        = *(volatile uint32_t *)(uintptr_t)src;
                    uint32_t u = *(volatile uint32_t *)
                        ((uint8_t *)(uintptr_t)src + 8);
                    int32_t dd = (int32_t)(u - v);
                    uint32_t mag = (dd < 0) ? 0u : (uint32_t)dd;
                    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 8)
                        = mag;
                    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4)
                        = *(volatile uint32_t *)
                          ((uint8_t *)(uintptr_t)src + 4);
                    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 12)
                        = *(volatile uint32_t *)
                          ((uint8_t *)(uintptr_t)src + 12);
                    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)src;
                    r3v = w2;
                    r0v = ext_08309260(0x08338D68u, 0x06053CC5u, 2u, w2);
                    r1v = 0x06053CC5u;
                    r2v = 2u;
                }
                off += 0x10u;
            }
        }
        ext_081fcb78(r0v, r1v, r2v, r3v);
    }
    return 0u;
}
