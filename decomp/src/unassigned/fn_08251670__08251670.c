/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08251670 — S605 CM4 image, flash 0x08251670, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08251670__08251670.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r0, [r3, #4]
 *   cbz r0, .L825167e_08251670
 *   ldr r3, [pc, #0x14]
 *   ldrb r0, [r3]
 *   eor.w r0, r0, #1
 *   .L825167e_08251670:
 *   and.w r0, r0, #1
 *   b.w ext_0820f430
 *   .word 0x1423ab20  @ pool +0x18
 *   .word 0x1423ab28  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820f430(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08251670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = a0; r1 = a1; r2 = a2; r3 = 0x1423ab20;
    r0 = *(uint8_t *)(uintptr_t)(r3 + 4);
    if (r0 == 0) {
        goto L825167e_08251670;
    }
    r3 = 0x1423ab28;
    r0 = *(uint8_t *)(uintptr_t)r3;
    r0 = r0 ^ 1;
L825167e_08251670:
    r0 = r0 & 1;
    return ext_0820f430(r0, r1, r2, r3);
}
