/*
 * app_fn_082E6840 -- S865 stock function at 0x082e6840.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditional they evaluate to; behaviour transcribed
 * block by block. The render's frame spill slot is dead
 * (its restore is never used), so no frame is retained.
 * When the a2 == 1 arm runs, the return value is the
 * divisor constant 0x04E2, exactly as the render leaves
 * it in the return register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e6840(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)(uintptr_t)a1 = w & ~0x00000003u;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4) = (uint16_t)h;
    uint32_t rem = w & 0x00000003u;
    if (rem == 0 || h != 0)
        return rem;
    uint32_t t = (rem * 0x0271u) >> 1;
    uint32_t ret = rem;
    if (a2 == 1u) {
        t += 0x0271u;
        ret = 0x04E2u;
        t = t - 0x04E2u * (uint32_t)((int32_t)t / (int32_t)0x04E2u);
    }
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4) = (uint16_t)t;
    return ret;
}
