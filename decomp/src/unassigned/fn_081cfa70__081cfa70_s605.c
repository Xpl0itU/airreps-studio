/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cfa70 — S605 CM4 image, flash 0x081CFA70, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cfa70__081cfa70.c.
 *
 * Original disassembly:
 *   cbz r0, .L81cfa7c_081cfa70
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2]
 *   str r0, [r2]
 *   .L81cfa78_081cfa70:
 *   mov r0, r3
 *   bx lr
 *   .L81cfa7c_081cfa70:
 *   mov r3, r0
 *   b .L81cfa78_081cfa70
 *   .word 0x142095bc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfa70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 == 0) {
        r3 = a0;
    } else {
        r3 = *(uint32_t *)(uintptr_t)0x142095bc;
        *(uint32_t *)(uintptr_t)0x142095bc = a0;
    }
    return r3;
}
