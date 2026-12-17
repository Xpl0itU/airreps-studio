/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824e3a4 — S605 CM4 image, flash 0x0824E3A4, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824e3a4__0824e3a4.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0]
 *   bx lr
 *   .word 0x1423aae4  @ pool +0x4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824e3a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 0x1423aae4u;
}
