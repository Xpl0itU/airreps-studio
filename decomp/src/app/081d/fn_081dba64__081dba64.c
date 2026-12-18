/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 4/4 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dba64 — S705 CM4 image, flash 0x081DBA64, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dba64__081dba64.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #0x4c]
 *   cbz r0, .L81dba74_081dba64
 *   orr.w r3, r3, #0x700
 *   .L81dba70_081dba64:
 *   str r3, [r2, #0x4c]
 *   bx lr
 *   .L81dba74_081dba64:
 *   bic.w r3, r3, #0x700
 *   b .L81dba70_081dba64
 *   .word 0x14206d88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dba64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;

    r3 = 0x14206d88u;
    r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x4c);
    if (a0 == 0) {
        goto L81dba74_081dba64;
    }
    r3 = r3 | 0x700u;
L81dba70_081dba64:
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x4c) = r3;
    return a0;
L81dba74_081dba64:
    r3 = r3 & ~0x700u;
    goto L81dba70_081dba64;
}
