/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08336f9c — S705 CM4 image, flash 0x08336F9C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08336f9c__08336f9c.c.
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

uint32_t fn_08336f9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r0 = 0xe000ed88;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r0;
    r1 = r1 | 0xf00000;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
