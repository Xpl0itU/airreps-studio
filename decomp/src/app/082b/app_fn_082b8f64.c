/*
 * app_fn_082B8F64 -- S865 stock function at 0x082b8f64.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the third
 * argument, as the render's tail leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b8f64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    ext_082cf634(a1, 0u, 0x0000000Bu, a2);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a2;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + h) = (uint8_t)0x26u;
    uint32_t end = a2 + h;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 1) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 180);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 3) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 182);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 5) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 184);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 7) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 186);
    uint32_t last = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 188);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 9) = (uint16_t)last;
    return ext_082d11a0(a2, 2u, last, end);
}
