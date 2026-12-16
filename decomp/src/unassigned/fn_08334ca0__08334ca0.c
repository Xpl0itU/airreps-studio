/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08334ca0 — S705 CM4 image, flash 0x08334CA0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08334ca0__08334ca0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   movs r2, #1
 *   str r2, [r3]
 *   bx lr
 *   .word 0x1420b66c  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334ca0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3, r2;
    r3 = 0x1420b66c;
    r2 = 1;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return a0;
}
