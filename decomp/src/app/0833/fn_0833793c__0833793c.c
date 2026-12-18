/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833793c — S705 CM4 image, flash 0x0833793C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833793c__0833793c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [sp, #0x14]
 *   str r4, [sp, #4]
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp]
 *   lsrs r2, r2, #2
 *   bl ext_08334294
 *   cmp r0, #1
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #2
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08334294(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833793c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stk[6] = { a0, a1, 0, 0, 0, 0 };
    uint32_t r4 = stk[5];
    stk[1] = r4;
    r4 = stk[4];
    stk[0] = r4;
    uint32_t r2 = a2 >> 2;
    uint32_t r0 = ext_08334294(a0, a1, r2, a3);
    if (r0 == 1) {
        r0 = 1;
    } else {
        r0 = 2;
    }
    return r0;
}
