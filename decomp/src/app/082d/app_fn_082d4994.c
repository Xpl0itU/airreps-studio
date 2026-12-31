/*
 * app_fn_082D4994 -- S865 stock function at 0x082d4994.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's two frame
 * stores are dead saves (no frame pointer escapes), so
 * the frame is dropped and the loads feeding them are
 * kept as volatile loads in the render's order. Returns
 * a1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d4994(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 684);
    uint32_t n = *(volatile uint16_t *)(uintptr_t)a1;
    (void)*(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 28);
    uint32_t dst = n + a1;
    (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t h18 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 18);
    ext_081fd344(0u, 0x060CB854u, 3u, h18);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 4) = 0x14u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 6) = 0x10u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 7) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 11) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 20);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 13);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 9) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 16);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 10) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 17);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 15) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 12);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 16) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 14);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 17) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 15);
    uint32_t p8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 8);
    uint32_t inner = *(volatile uint16_t *)(uintptr_t)p8;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 18) =
        (uint16_t)inner;
    return ext_082d11a0(a1, 6u, 3u, inner);
}
