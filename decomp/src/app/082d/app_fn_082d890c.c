/*
 * app_fn_082D890C -- S865 stock function at 0x082d890c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditionals they evaluate to; behaviour transcribed
 * block by block. The render's frame spill slots are
 * dead, so no frame is retained. The two differences are
 * sign-extended from 16 bits and absolutised exactly as
 * the render's IT arms compute them; the return value is
 * the smaller of the two (with the render's zero
 * substitutions from the +16 / +34 fields).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d890c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t x = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 20);
    uint32_t y = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 38);
    int32_t sx = (int32_t)((x - a1) << 16) >> 16;
    int32_t sy = (int32_t)((y - a1) << 16) >> 16;
    uint32_t ax = (uint32_t)(sx < 0 ? -sx : sx) & 0xFFFFu;
    uint32_t ay = (uint32_t)(sy < 0 ? -sy : sy) & 0xFFFFu;
    if (ax == 0)
        ax = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16);
    if (ay == 0)
        ay = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 34);
    uint32_t out = ay >= ax ? ax : ay;
    if (x == y) {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 20) =
            (uint16_t)(*(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16) + x);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 38) =
            (uint16_t)(x + *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 34));
    } else if (x < y) {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 20) =
            (uint16_t)(x + *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16));
    } else {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 38) =
            (uint16_t)(y + *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 34));
    }
    *(volatile uint8_t *)(uintptr_t)a0 =
        (uint8_t)(*(volatile uint8_t *)(uintptr_t)a0 & ~0x00000006u);
    return out;
}
