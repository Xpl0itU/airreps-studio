/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08237eac — S605 CM4 image, flash 0x08237EAC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08237eac__08237eac.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081d9b10
 *   pop.w {r3, lr}
 *   b.w ext_081d99d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d99d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237eac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d9b10(a0, a1, a2, a3);
    return ext_081d99d4(r0, a1, a2, a3);
}
