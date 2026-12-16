/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d9c48 — S705 CM4 image, flash 0x081D9C48, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9c48__081d9c48.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   ldr r2, [pc, #8]
 *   mov r1, r3
 *   movs r0, #1
 *   b.w ext_081d9428
 *   .word 0x04258328  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9c48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0;
    r2 = 0x04258328;
    r1 = r3;
    r0 = 1;
    return ext_081d9428(r0, r1, r2, r3);
}
