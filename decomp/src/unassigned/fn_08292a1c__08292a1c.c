/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_08292a1c — S705 CM4 image, flash 0x08292A1C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_08292a1c__08292a1c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0x142414f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08292a1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = *(uint32_t *)(uintptr_t)0x08292a28;
    a0 = *(uint32_t *)(uintptr_t)0x142414f4;
    a3 = a0 - 1u;
    a0 = 0u - a3;
    uint32_t c = (a3 == 0u) ? 1u : 0u;
    a0 = a0 + a3 + c;
    return a0;
}
