/*
 * distribute_offsets_four_records__082b5eee -- S865 stock function at 0x082b5eee.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t distribute_offsets_four_records__082b5eee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80) = 0u;
    uint32_t acc = 0;
    uint32_t end = a0 + 0x1Cu;
    for (uint32_t p = a0 + 0x0Cu; p != end; p += 4u) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)p;
        if (w != 0) acc += *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 68);
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80)
        = acc * (a1 - 1u);
    for (uint32_t p = a0 + 0x0Cu; p != end; p += 4u) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)p;
        if (w == 0) continue;
        uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80)
            + *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 68);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80) = cur;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 64) = cur;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)w + 25) = (uint8_t)a1;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 60) = acc;
    }
    return a0;
}
