/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823bcb0 — S705 CM4 image, flash 0x0823BCB0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823bcb0__0823bcb0.c.
 *
 * Original disassembly:
 *   push {r4}
 *   cbz r0, .L823bcc4_0823bcb0
 *   ldr r4, [r0]
 *   cbz r4, .L823bcc4_0823bcb0
 *   ldr r3, [r0, #8]
 *   cbz r3, .L823bcc4_0823bcb0
 *   ldr.w r4, [sp], #4
 *   b.w ext_0823bba0
 *   .L823bcc4_0823bcb0:
 *   ldr r0, [pc, #4]
 *   ldr.w r4, [sp], #4
 *   bx lr
 *   .word 0xffffaf00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bba0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823bcb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;
    uint32_t r4 = 0;
    if (r0 == 0) {
        goto L823bcc4_0823bcb0;
    }
    r4 = *(uint32_t *)(uintptr_t)r0;
    if (r4 == 0) {
        goto L823bcc4_0823bcb0;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    if (r3 == 0) {
        goto L823bcc4_0823bcb0;
    }
    return ext_0823bba0(r0, a1, a2, r3);
L823bcc4_0823bcb0:
    r0 = 0xffffaf00;
    return r0;
}
