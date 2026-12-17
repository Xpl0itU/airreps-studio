/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833fce8 — S605 CM4 image, flash 0x0833FCE8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833fce8__0833fce8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   bl ext_0833fcc0
 *   pop.w {r3, lr}
 *   mov r0, r1
 *   b.w ext_0833fc78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fcc0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833fce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    (void)ext_0833fcc0(a0, r1, a2, a3);
    return ext_0833fc78(r1, r1, a2, a3);
}
