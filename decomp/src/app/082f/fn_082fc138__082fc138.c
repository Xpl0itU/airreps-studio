/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_082fc138 — S705 CM4 image, flash 0x082FC138, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_082fc138__082fc138.c.
 *
 * Original disassembly:
 *   vmov.w r3, s0
 *   bic.w r3, r3, #0x80000000
 *   vmov.w s0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fc138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t s0 = 0;
    uint32_t r3 = s0;
    r3 = r3 & 0x7fffffffu;
    s0 = r3;
    return a0;
}
