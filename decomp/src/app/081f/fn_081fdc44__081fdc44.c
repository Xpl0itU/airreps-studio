/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fdc44 — S605 CM4 image, flash 0x081FDC44, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdc44__081fdc44.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0x1a
 *   bl ext_081cc444
 *   pop.w {r3, lr}
 *   movs r0, #0x1d
 *   b.w ext_081cc444
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc444(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdc44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081cc444(0x1a, a1, a2, a3);
    return ext_081cc444(0x1d, a1, a2, a3);
}
