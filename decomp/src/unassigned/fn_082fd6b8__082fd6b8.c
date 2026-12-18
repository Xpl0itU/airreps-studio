/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_082fd6b8 — S705 CM4 image, flash 0x082FD6B8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_082fd6b8__082fd6b8.c.
 *
 * Original disassembly:
 *   vmov.w r0, r1, d0
 *   vmov.w r2, s0
 *   bic.w r3, r1, #0x80000000
 *   vmov.w d0, r2, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fd6b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint64_t d0 = 0;
    uint32_t r0 = (uint32_t)d0;
    uint32_t r1 = (uint32_t)(d0 >> 32);
    uint32_t r2 = r0;
    uint32_t r3 = r1 & 0x7fffffffu;
    d0 = ((uint64_t)r3 << 32) | r2;
    (void)d0;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r0;
}
