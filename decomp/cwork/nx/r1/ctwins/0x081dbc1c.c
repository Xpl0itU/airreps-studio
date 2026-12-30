/*
 * app_fn_081DBC1C -- S865 stock function at 0x081dbc1c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The global pointer is
 * reloaded before each step, as rendered, and the +116
 * accumulations all start from the first read of that
 * word.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081db890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dbc1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t GP = 0x14206D88u;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)GP;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 4);
    uint32_t w2 = w | 0x00160000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 4) = w2;
    ext_081db890(0u, 0u, base, w2);
    base = *(volatile uint32_t *)(uintptr_t)GP;
    uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 116);
    uint32_t v1 = v | 0x2000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 116) = v1;
    ext_08308fc0(0x32u, 0u, v1, base);
    base = *(volatile uint32_t *)(uintptr_t)GP;
    uint32_t v2 = v | 0x3000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 116) = v2;
    ext_08308fc0(0x41u, 0u, v2, base);
    base = *(volatile uint32_t *)(uintptr_t)GP;
    uint32_t v3 = v | 0x3100u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 116) = v3;
    uint32_t u = ext_08308fc0(5u, 0u, v3, base);
    base = *(volatile uint32_t *)(uintptr_t)GP;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 112) = 0x00010002u;
    return u;
}
