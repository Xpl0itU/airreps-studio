/*
 * write_record_tail_fields__082d49f8 -- S865 stock function at 0x082d49f8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. One volatile load whose value
 * only fed a frame slot is kept as a load.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t write_record_tail_fields__082d49f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t p = a2 + *(volatile uint16_t *)(uintptr_t)a2;
    (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    ext_081fd344(0u, 0x060CB89Cu, 2u, a1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 6) = 4u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 4) = (uint8_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 7) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2) = 9u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 3) = 0u;
    return a2;
}
