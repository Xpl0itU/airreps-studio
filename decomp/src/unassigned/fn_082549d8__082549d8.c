/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082549d8 — S605 CM4 image, flash 0x082549D8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082549d8__082549d8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_082546c8
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08306148
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082546c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082549d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_082546c8(a0, 0, a2, a3);
    return ext_08306148(r4, 0, a2, a3);
}
