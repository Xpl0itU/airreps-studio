/*
 * hw_field_table_select__0835ead4 -- S865 stock function at 0x0835ead4.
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

uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t hw_field_table_select__0835ead4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t v = *(volatile uint8_t *)(uintptr_t)(0xB0010000u + 468u) & 7u;
    const uint32_t tbl = 0x14245FFCu;
    if (v == 2u) return *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 4);
    if (v == 4u) return *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 8);
    if (v == 1u) return *(volatile uint32_t *)(uintptr_t)tbl;
    ext_08366848(0x0832E881u, 0x08331212u, 0x8Eu, v);
    return 0;
}
