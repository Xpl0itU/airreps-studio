/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dab90 — S605 CM4 image, flash 0x081DAB90, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dab90__081dab90.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #4
 *   str r4, [sp, #4]
 *   ldrb.w r4, [sp, #0x10]
 *   str r4, [sp]
 *   bl ext_081daa58
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081daa58(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dab90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081daa58(a0, a1, a2, a3);
}
