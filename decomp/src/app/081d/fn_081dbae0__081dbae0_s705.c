/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dbae0 — S705 CM4 image, flash 0x081DBAE0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dbae0__081dbae0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #4]
 *   bic.w r3, r3, #0x3000000
 *   orr.w r0, r3, r0, lsl #24
 *   str r0, [r2, #4]
 *   bx lr
 *   .word 0x14206d88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    r3 = r3 & ~0x3000000u;
    uint32_t r0 = r3 | (a0 << 24);
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r0;
    return r0;
}
