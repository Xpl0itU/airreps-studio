/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db9f0 — S705 CM4 image, flash 0x081DB9F0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db9f0__081db9f0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   lsls r0, r0, #0x18
 *   ldr r3, [r2]
 *   cbz r1, .L81dba00_081db9f0
 *   orrs r3, r0
 *   .L81db9fc_081db9f0:
 *   str r3, [r2]
 *   bx lr
 *   .L81dba00_081db9f0:
 *   bic.w r3, r3, r0
 *   b .L81db9fc_081db9f0
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db9f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)0x14206d88;
    a0 = a0 << 0x18;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    if (a1 == 0) {
        r3 = r3 & ~a0;
    } else {
        r3 = r3 | a0;
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
