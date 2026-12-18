/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08261568 — S705 CM4 image, flash 0x08261568, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08261568__08261568.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826146c
 *   ldr r0, [pc, #4]
 *   pop {r3, pc}
 *   .word 0x14208898  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826146c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0826146c(a0, a1, a2, a3);
    return 0x14208898u;
}
