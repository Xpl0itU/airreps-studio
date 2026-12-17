/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f3a48 — S605 CM4 image, flash 0x081F3A48, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f3a48__081f3a48.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, lr}
 *   ldrsh.w r4, [sp, #0x18]
 *   str r0, [sp]
 *   strd.w r3, r4, [sp, #4]
 *   movs r0, #3
 *   mov r3, r2
 *   mov r2, r1
 *   movs r1, #1
 *   bl ext_081f1848
 *   add sp, #0x10
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f1848(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f3a48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r4 = 0;
    uint32_t r0 = ext_081f1848(3, 1, a1, a2);
    return r0;
}
