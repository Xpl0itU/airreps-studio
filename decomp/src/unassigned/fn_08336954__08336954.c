/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08336954 — S705 CM4 image, flash 0x08336954, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08336954__08336954.c.
 *
 * Original disassembly:
 *   mov r3, r2
 *   mov r2, r1
 *   mov r1, r0
 *   ldr r0, [pc, #4]
 *   b.w ext_0833676c
 *   .word 0x142056c9  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833676c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    return ext_0833676c(0x142056c9, a0, a1, a2);
}
