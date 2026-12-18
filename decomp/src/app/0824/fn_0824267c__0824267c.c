/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824267c — S605 CM4 image, flash 0x0824267C, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824267c__0824267c.c.
 *
 * Original disassembly:
 *   movs r0, #2
 *   b ext_08242676
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242676(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824267c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08242676(2, a1, a2, a3);
}
