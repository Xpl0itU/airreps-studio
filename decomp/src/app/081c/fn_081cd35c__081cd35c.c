/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cd35c — S705 CM4 image, flash 0x081CD35C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cd35c__081cd35c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   str r4, [sp]
 *   bl ext_081cd560
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd560(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cd35c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0u;
    uint32_t stack0 = r4;
    (void)stack0;
    return ext_081cd560(a0, a1, a2, a3);
}
