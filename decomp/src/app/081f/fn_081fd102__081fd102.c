/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd102 — S705 CM4 image, flash 0x081FD102, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd102__081fd102.c.
 *
 * Original disassembly:
 *   push {r4}
 *   ldrb.w r4, [sp, #4]
 *   str r4, [sp, #4]
 *   uxth r2, r2
 *   ldr.w r4, [sp], #4
 *   b.w ext_083021c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083021c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd102(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 & 0xffff;
    return ext_083021c8(a0, a1, r2, a3);
}
