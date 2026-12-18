/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822699c — S605 CM4 image, flash 0x0822699C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822699c__0822699c.c.
 *
 * Original disassembly:
 *   cbz r0, .L82269a6_0822699c
 *   ldr r3, [pc, #0xc]
 *   str r0, [r3]
 *   movs r0, #0
 *   bx lr
 *   .L82269a6_0822699c:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14207344  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822699c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 == 0) {
        goto L82269a6_0822699c;
    }
    r3 = 0x14207344u;
    *(uint32_t *)(uintptr_t)r3 = r0;
    r0 = 0;
    return r0;
L82269a6_0822699c:
    return 0xffffffffu;
}
