/*
 * app_fn_0827902C -- S865 stock function at 0x0827902C.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores of
 * the a0 + 35..40 bytes are never passed anywhere or
 * reloaded and are not reproduced; the byte at a0 + 40 is
 * still loaded, as the first call's fourth argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827902c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 118) == 0)
        return 0u;
    uint32_t dst = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    uint32_t b40 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 40);
    ext_081fc2e4(0x0830F803u, 0x060463A0u, 6u, b40);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 2)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 24);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 3)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 25);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 32)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 55);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 33)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 61);
    uint32_t w63 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 63);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 35) = (uint16_t)w63;
    ext_08283798(dst + 0x25u, a0 + 0x6Cu, 8u, w63);
    ext_08283798(dst + 4u, a0 + 0x1Bu, 7u, w63);
    ext_08283798(dst + 0x0Bu, a0 + 0x22u, 7u, w63);
    ext_08283798(dst + 0x12u, a0 + 0x29u, 7u, w63);
    ext_08283798(dst + 0x19u, a0 + 0x30u, 7u, w63);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12) = w + 0x2Du;
    return 0u;
}
