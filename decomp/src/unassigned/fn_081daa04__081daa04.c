/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081daa04 — S705 CM4 image, flash 0x081DAA04, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081daa04__081daa04.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #4
 *   str r4, [sp, #4]
 *   ldrb.w r4, [sp, #0x10]
 *   str r4, [sp]
 *   bl ext_081da918
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081da918(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081daa04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp[0x14] = {0};
    uint32_t r4 = 4;
    *(uint32_t *)(sp + 4) = r4;
    r4 = *(uint8_t *)(sp + 0x10);
    *(uint32_t *)(sp + 0) = r4;
    return ext_081da918(a0, a1, a2, a3);
}
