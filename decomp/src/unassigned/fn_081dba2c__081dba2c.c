/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 4/4 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dba2c — S705 CM4 image, flash 0x081DBA2C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dba2c__081dba2c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2]
 *   cbz r1, .L81dba3e_081dba2c
 *   orrs r0, r3
 *   .L81dba36_081dba2c:
 *   str r0, [r2]
 *   movs r0, #1
 *   b.w ext_08301258
 *   .L81dba3e_081dba2c:
 *   bic.w r0, r3, r0
 *   b .L81dba36_081dba2c
 *   .word 0x14206d88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dba2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88u;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)(uintptr_t)r2;
    if (a1 == 0) {
        a0 = r3 & ~a0;
    } else {
        a0 = a0 | r3;
    }
    *(uint32_t *)(uintptr_t)r2 = a0;
    return ext_08301258(1, a1, r2, r3);
}
