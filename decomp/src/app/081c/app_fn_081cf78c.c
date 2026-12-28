/*
 * app_fn_081CF78C -- S865 stock function at 0x081cf78c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The pointer at a1 + 176 is
 * reloaded before each byte store, as rendered. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cf78c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a2; (void)a3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 188) = 0x01000300u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 220) = 0x142011D1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 224) = 0x142019A9u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 216) = 0x14201921u;
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 176);
    uint32_t q = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 172);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 22) = 0xFFu;
    p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 176);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 23) = 0x38u;
    p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 176);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 20) = 0x42u;
    p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 176);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 21) = 0x48u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 6) = 0x38u;
    return 0;
}
