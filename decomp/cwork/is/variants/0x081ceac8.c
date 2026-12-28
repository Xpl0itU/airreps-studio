/*
 * table_bit_mask_apply__081ceac8 -- S865 stock function at 0x081CEAC8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's shift helper
 * yields 0 for shift amounts of 32 and above, which the
 * mask expression below reproduces explicitly. Proof is
 * the fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t table_bit_mask_apply__081ceac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (a0 > 0x17u)
        return ~1u;
    uint32_t rec = 0x16u * a0 + 0x0830C4AFu;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 19);
    if (b != 0xFFu) {
        uint32_t mask = b < 32u ? (1u << b) : 0u;
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 17);
        *(volatile uint32_t *)(uintptr_t)(h + 0xA20C0008u) = mask;
    }
    return 0u;
}
