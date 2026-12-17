/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f7f30 — S605 CM4 image, flash 0x081F7F30, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f7f30__081f7f30.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   ldr r0, [pc, #8]
 *   it ne
 *   movne r0, #0
 *   bx lr
 *   .word 0x0830b36c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f7f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0830b36c;
    if (a0 != 1) {
        r0 = 0;
    }
    return r0;
}
