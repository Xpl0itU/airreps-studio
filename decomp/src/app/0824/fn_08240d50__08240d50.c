/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08240d50 — S705 CM4 image, flash 0x08240D50, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08240d50__08240d50.c.
 *
 * Original disassembly:
 *   movs r0, #2
 *   b ext_08240d4a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240d4a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240d50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08240d4a(2, a1, a2, a3);
}
