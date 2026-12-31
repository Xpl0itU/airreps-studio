/*
 * app_fn_082B08F8 -- S865 stock function at 0x082b08f8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b08f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    ext_082cf634(a0, 1u, 9u, a1);
    uint32_t n = *(volatile uint16_t *)(uintptr_t)a1;
    uint32_t p = a1 + n;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + n) = 0x75u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2) = 0x48u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 3) = 0x44u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1) = 2u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 4) = 0x54u;
    ext_08309de0(p + 5u, 0x142423CCu, 4u, 0x54u);
    return ext_082d11a0(a1, 2u, 4u, 0x54u);
}
