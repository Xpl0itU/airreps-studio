/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 4/4 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dba0c — S705 CM4 image, flash 0x081DBA0C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dba0c__081dba0c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3]
 *   orr.w r0, r0, r0, lsl #16
 *   ldr r3, [r2]
 *   cbz r1, .L81dba22_081dba0c
 *   orrs r3, r0
 *   .L81dba1a_081dba0c:
 *   str r3, [r2]
 *   movs r0, #1
 *   b.w ext_08301258
 *   .L81dba22_081dba0c:
 *   bic.w r3, r3, r0
 *   b .L81dba1a_081dba0c
 *   .word 0x14206d88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dba0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r0 = a0 | (a0 << 16);
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    if (a1 != 0) {
        r3 = r3 | r0;
    } else {
        r3 = r3 & ~r0;
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return ext_08301258(1, a1, r2, r3);
}
