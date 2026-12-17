/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835e370 — S605 CM4 image, flash 0x0835E370, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835e370__0835e370.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   add.w r0, r0, r0, lsl #1
 *   add.w r0, r3, r0, lsl #2
 *   b.w ext_08343028
 *   .word 0x142458a8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08343028(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835e370(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142458a8;
    uint32_t r0 = a0 + (a0 << 1);
    r0 = r3 + (r0 << 2);
    return ext_08343028(r0, a1, a2, a3);
}
