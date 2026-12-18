/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833c09c — S705 CM4 image, flash 0x0833C09C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833c09c__0833c09c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   bl ext_0833c074
 *   pop.w {r3, lr}
 *   mov r0, r1
 *   b.w ext_0833c02c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833c02c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c074(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833c09c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r3 = a3;
    uint32_t r0 = ext_0833c074(a0, r1, a2, r3);
    r3 = a3;
    r0 = r1;
    return ext_0833c02c(r0, r1, a2, r3);
}
