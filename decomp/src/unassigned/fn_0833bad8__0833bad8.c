/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833bad8 — S605 CM4 image, flash 0x0833BAD8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833bad8__0833bad8.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [sp, #0x14]
 *   str r4, [sp, #4]
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp]
 *   lsrs r2, r2, #2
 *   bl ext_08338430
 *   cmp r0, #1
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #2
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08338430(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833bad8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp0 = 0;
    uint32_t sp4 = 0;
    uint32_t sp10 = 0;
    uint32_t sp14 = 0;
    uint32_t r4 = sp14;
    sp4 = r4;
    r4 = sp10;
    sp0 = r4;
    (void)sp0;
    uint32_t r2 = a2 >> 2;
    uint32_t r0 = ext_08338430(a0, a1, r2, a3);
    if (r0 == 1) {
        r0 = 1;
    } else {
        r0 = 2;
    }
    return r0;
}
