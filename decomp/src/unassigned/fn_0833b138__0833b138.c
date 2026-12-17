/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833b138 — S605 CM4 image, flash 0x0833B138, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833b138__0833b138.c.
 *
 * Original disassembly:
 *   ldr.w r0, [pc, #0xc]
 *   ldr r1, [r0]
 *   orr.w r1, r1, #0xf00000
 *   str r1, [r0]
 *   bx lr
 *   .word 0xe000ed88  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0xe000ed88u;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r0;
    r1 = r1 | 0xf00000u;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
