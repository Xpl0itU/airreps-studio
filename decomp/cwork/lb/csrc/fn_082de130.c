/*
 * app_fn_082DE130 -- S865 stock function at 0x082de130.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Returns the end pointer.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082de130(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t end = a0 + len;
    uint32_t dst = *(volatile uint32_t *)((uint8_t *)(uintptr_t)end + 4);
    *(volatile uint16_t *)(uintptr_t)dst = 0x14u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 12) = 2u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 14) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 13) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1);
    const uint32_t G = 0x04297350u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 8) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)end + 4);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 13);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 13) =
        (uint8_t)(b & ~7u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 16) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 18) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 94) = 1u;
    return end;
}
