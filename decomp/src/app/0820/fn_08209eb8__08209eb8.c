/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 62 seeded input cases (66 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08209eb8 — S605 CM4 image, flash 0x08209EB8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08209eb8__08209eb8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   cbz r3, .L8209ec2_08209eb8
 *   movs r1, #0
 *   bx r3
 *   .L8209ec2_08209eb8:
 *   bx lr
 *   .word 0x14232d2c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08209eb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;

    r3 = 0x14232d2c;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 == 0) {
        return r0;
    }
    r1 = 0;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
}
