/*
 * app_fn_082B54C4 -- S865 stock function at 0x082b54c4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The source pointer is
 * reloaded from g + 296 before each halfword copy, as
 * rendered. Returns a1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b54c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    ext_082cf634(a0, 0u, 9u, a1);
    uint32_t n = *(volatile uint16_t *)(uintptr_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + n) = 0x14u;
    uint32_t dst = a1 + n;
    uint32_t src;
    src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 296);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 1) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 2);
    src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 296);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 4);
    src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 296);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 5) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 6);
    src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 296);
    uint32_t hw8 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 8);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 7) = (uint16_t)hw8;
    return ext_082d11a0(a1, 2u, hw8, dst);
}
