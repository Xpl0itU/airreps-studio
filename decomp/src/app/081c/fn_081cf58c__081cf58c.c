/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cf58c — S705 CM4 image, flash 0x081CF58C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cf58c__081cf58c.c.
 *
 * Original disassembly:
 *   cbz r0, .L81cf59e_081cf58c
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   str r3, [r0]
 *   clz.w r0, r3
 *   lsrs r0, r0, #5
 *   rsbs r0, r0, #0
 *   bx lr
 *   .L81cf59e_081cf58c:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14209864  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cf58c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0xFFFFFFFFu;
    }
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14209864u;
    *(uint32_t *)(uintptr_t)a0 = r3;
    uint32_t r0 = 0;
    if (r3 == 0) {
        r0 = 32;
    } else {
        uint32_t v = r3;
        while ((v & 0x80000000u) == 0) {
            r0++;
            v <<= 1;
        }
    }
    r0 = r0 >> 5;
    r0 = 0 - r0;
    return r0;
}
