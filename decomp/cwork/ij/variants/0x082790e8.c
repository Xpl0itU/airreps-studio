/*
 * app_fn_082790E8 -- S865 stock function at 0x082790E8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; the branch
 * structure and memory traffic below are transcribed block
 * by block from the render. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd9f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082790e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return 0;
    uint32_t w = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t ret = ext_081fd9f8(w, a1, a2, a3);
    if (ret != 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 118) = 0;
        uint32_t idx = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1);
        uint32_t half = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)(a1 + (idx << 1)) + 1)
            = (uint16_t)half;
        uint32_t idx2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1)
            = (uint8_t)(idx2 + 1u);
        return ret;
    }
    uint32_t v104 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 104);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 118) = 1;
    volatile uint8_t *cell = (volatile uint8_t *)(uintptr_t)0x142086D0u;
    if (v104 == 0
        && *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 100) == 0
        && *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) == 0
        && *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 56) == 0) {
        cell[1] = (uint8_t)(cell[1] + 1u);
        return 0;
    }
    *cell = 0;
    return 1;
}
