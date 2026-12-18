/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823d5dc — S605 CM4 image, flash 0x0823D5DC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823d5dc__0823d5dc.c.
 *
 * Original disassembly:
 *   push {r4}
 *   cbz r0, .L823d5f0_0823d5dc
 *   ldr r4, [r0]
 *   cbz r4, .L823d5f0_0823d5dc
 *   ldr r3, [r0, #8]
 *   cbz r3, .L823d5f0_0823d5dc
 *   ldr.w r4, [sp], #4
 *   b.w ext_0823d4cc
 *   .L823d5f0_0823d5dc:
 *   ldr r0, [pc, #4]
 *   ldr.w r4, [sp], #4
 *   bx lr
 *   .word 0xffffaf00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d4cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823d5dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    if (a0 != 0) {
        r4 = *(uint32_t *)(uintptr_t)a0;
        if (r4 != 0) {
            uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
            if (r3 != 0) {
                return ext_0823d4cc(a0, a1, a2, r3);
            }
        }
    }
    return 0xffffaf00;
}
