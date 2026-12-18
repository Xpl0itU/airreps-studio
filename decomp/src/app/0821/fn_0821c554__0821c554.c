/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821c554 — S605 CM4 image, flash 0x0821C554, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821c554__0821c554.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0821c290
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0821c410
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821c290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c410(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821c554(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_0821c290(a0, a1, a2, a3);
    return ext_0821c410(r4, a1, a2, a3);
}
