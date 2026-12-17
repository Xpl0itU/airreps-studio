/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824eb92 — S605 CM4 image, flash 0x0824EB92, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824eb92__0824eb92.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #5
 *   bl ext_08255078
 *   pop.w {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #0x13
 *   b.w ext_08255078
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255078(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824eb92(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 1u;
    uint32_t r1 = 0u;
    uint32_t r0 = 5u;
    (void)ext_08255078(r0, r1, r2, a3);
    r2 = 1u;
    r1 = 0u;
    r0 = 0x13u;
    return ext_08255078(r0, r1, r2, a3);
}
