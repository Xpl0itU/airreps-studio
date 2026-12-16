/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08334590 — S705 CM4 image, flash 0x08334590, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08334590__08334590.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   ldr r3, [r2]
 *   adds r3, #1
 *   str r3, [r2]
 *   bx lr
 *   .word 0x1420b5e4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334590(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r2 = 0x1420b5e4;
    r3 = *(uint32_t *)(uintptr_t)r2;
    r3 += 1;
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
