/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b7cc8 — S605 CM4 image, flash 0x082B7CC8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b7cc8__082b7cc8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov r0, r1
 *   bl ext_082b7c94
 *   mov r1, r0
 *   mov r0, r4
 *   bl ext_082b7c10
 *   pop.w {r4, lr}
 *   b.w ext_082b7c6c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a1;
    r0 = ext_082b7c94(r0, a1, a2, a3);
    uint32_t r1 = r0;
    r0 = r4;
    r0 = ext_082b7c10(r0, r1, a2, a3);
    return ext_082b7c6c(r0, r1, a2, a3);
}
