/*
 * get_buffer_write_one_byte_header__081f46e4 -- S865 stock function at 0x081f46e4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the second
 * callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f45ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_write_one_byte_header__081f46e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_081ed0f0(0x00000001u, a1, a2, a3);
    if (u != 0)
        *(volatile uint8_t *)(uintptr_t)u = (uint8_t)a0;
    uint32_t v = ext_081f45ac(0x00000014u, u, a2, a3);
    if (v != 0 && u != 0)
        ext_081ed10c(u, u, a2, a3);
    return v;
}
