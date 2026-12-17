/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081da08c — S605 CM4 image, flash 0x081DA08C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081da08c__081da08c.c.
 *
 * Original disassembly:
 *   movs r0, #0xd
 *   b ext_081d9de2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9de2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da08c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d9de2(0xd, a1, a2, a3);
}
