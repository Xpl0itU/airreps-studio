/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828a886 — S605 CM4 image, flash 0x0828A886, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828a886__0828a886.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   b ext_0828a876
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a876(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828a886(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0828a876(a0, a1, a2, 0);
}
