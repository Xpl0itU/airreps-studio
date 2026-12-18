/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fdc90 — S605 CM4 image, flash 0x081FDC90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdc90__081fdc90.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   strd.w r2, r1, [sp]
 *   bl ext_081fcab8
 *   ldrd.w r2, r1, [sp]
 *   mov r3, r0
 *   mov r0, r4
 *   add sp, #8
 *   pop.w {r4, lr}
 *   b.w ext_081fcb4c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcab8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb4c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdc90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081fcab8(a0, a1, a2, a3);
    return ext_081fcb4c(r4, a1, a2, r0);
}
