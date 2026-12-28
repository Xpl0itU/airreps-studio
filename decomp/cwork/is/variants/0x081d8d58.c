/*
 * log_dump_four_records__081d8d58 -- S865 stock function at 0x081d8d58.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render stores each field
 * to its frame slot before the matching log call, but no
 * frame pointer escapes and the calls do not read the
 * slot, so the frame is dropped and the field loads are
 * kept as volatile loads in the render's order. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t log_dump_four_records__081d8d58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t base = 0x1420A14Eu;
    for (uint32_t i = 0; i < 4; i++) {
        const uint8_t *rec = (const uint8_t *)(uintptr_t)(base + 6u * i);
        (void)*(volatile uint8_t *)(rec + 0);
        ext_08309260(0x08339318u, 0x0600D5D6u, 2u, i);
        (void)*(volatile int16_t *)(rec + 2);
        ext_08309260(0x08339318u, 0x0600D5D6u + 0x38u, 2u, i);
        (void)*(volatile uint8_t *)(rec + 4);
        ext_08309260(0x08339318u, 0x0600D649u, 2u, i);
        (void)*(volatile uint8_t *)(rec + 5);
        ext_08309260(0x08339318u, 0x0600D67Fu, 2u, i);
    }
    return 0;
}
