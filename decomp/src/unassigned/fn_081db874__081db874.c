/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db874 — S705 CM4 image, flash 0x081DB874, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db874__081db874.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   ldr r2, [r3]
 *   cbz r0, .L81db884_081db874
 *   orr.w r2, r2, #0x100
 *   .L81db880_081db874:
 *   str r2, [r3]
 *   bx lr
 *   .L81db884_081db874:
 *   bic.w r2, r2, #0x100
 *   b .L81db880_081db874
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    if (a0 == 0) {
        r2 = r2 & ~0x100;
    } else {
        r2 = r2 | 0x100;
    }
    *(uint32_t *)(uintptr_t)r3 = r2;
    return a0;
}
