/*
 * get_record_init_fields__08364e20 -- S865 stock function at 0x08364e20.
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

uint32_t ext_08346e74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_record_init_fields__08364e20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t p = ext_08346e74(a0 + 0x1Cu, 1u, a2, a3);
    if (p == 0)
        return 0;
    ext_08366578(p, 0u, 0x14u, a3);
    *(volatile uint16_t *)(uintptr_t)p = 0x1Cu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 18) = 0x1Cu;
    ext_08366578(p + 0x18u, 0u, 4u, 0x1Cu);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 8) = 0u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 16) = (uint16_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12) = 2u;
    return p;
}
