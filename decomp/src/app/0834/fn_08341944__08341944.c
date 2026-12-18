/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08341944 — S605 CM4 image, flash 0x08341944, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08341944__08341944.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   mov.w r2, #0x10000000
 *   str r2, [r3]
 *   dsb.w sy
 *   isb.w sy
 *   bx lr
 *   .word 0xe000ed04  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08341944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xe000ed04u;
    *(uint32_t *)(uintptr_t)r3 = 0x10000000u;
    /* barrier */
    /* barrier */
    return a0;
}
