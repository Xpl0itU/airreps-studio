/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d8554 — S605 CM4 image, flash 0x081D8554, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d8554__081d8554.c.
 *
 * Original disassembly:
 *   mov.w r3, #0x200
 *   b ext_081d8550
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8550(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d8554(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d8550(a0, a1, a2, 0x200);
}
