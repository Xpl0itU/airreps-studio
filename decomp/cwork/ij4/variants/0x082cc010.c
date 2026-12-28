/*
 * app_fn_082CC010 -- S865 stock function at 0x082cc010.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed as the explicit unsigned
 * (value > 0x7B) case. No frame is retained. The return
 * value is the first argument, advanced by its own
 * halfword on the over-threshold arm, as the render
 * leaves it in the return register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc010(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 808);
    if (b != 1)
        return a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 809) = (uint8_t)b;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)h + a0) >> 1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 811) = (uint8_t)v;
    uint32_t ret = a0;
    uint32_t out = 0;
    if (v > 0x0000007Bu) {
        ret = a0 + *(volatile uint16_t *)(uintptr_t)a0;
        out = *(volatile uint8_t *)((uint8_t *)(uintptr_t)ret + 1);
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 812) = (uint8_t)out;
    return ret;
}
