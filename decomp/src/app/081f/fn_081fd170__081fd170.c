/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd170 — S705 CM4 image, flash 0x081FD170, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd170__081fd170.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   strd.w r2, r1, [sp]
 *   bl ext_081fbf98
 *   ldrd.w r2, r1, [sp]
 *   mov r3, r0
 *   mov r0, r4
 *   add sp, #8
 *   pop.w {r4, lr}
 *   b.w ext_081fc02c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fbf98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc02c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fbf98(a0, a1, a2, a3);
    return ext_081fc02c(a0, a1, a2, r0);
}
