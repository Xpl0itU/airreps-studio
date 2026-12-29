/*
 * count_matching_records__081eb1b8 -- S865 stock function at 0x081eb1b8.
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

uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t count_matching_records__081eb1b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    if (a0 == 0) {
        ext_08309260(0x08338DD8u, 0x0601F6C7u, 0u, a3);
        return 0;
    }
    uint32_t acc = 0;
    uint32_t ptr = 0x1423095Cu;
    for (uint32_t i = 0; ; i++) {
        if (i == 4u) {
            ext_08309260(0x08338DD8u, 0x0601F769u, 1u, acc);
            return acc;
        }
        ext_08309260(0x08338DD8u, 0x0601F719u, 1u, i);
        uint32_t h = (*(volatile uint16_t *)(
            (uint8_t *)(uintptr_t)ptr + 4) - 1u) & 0xFFFFu;
        if (h <= 0xFFFDu) {
            uint32_t t = ext_083056a8(ptr + 8u, a0, 6u, h);
            if (t == 0) acc = (acc + 7u) & 0xFFu;
        }
        ptr = ptr + 0x1Cu;
    }
}
