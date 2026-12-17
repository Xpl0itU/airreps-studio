/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e30f4 — S605 CM4 image, flash 0x081E30F4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e30f4__081e30f4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [sp, #8]
 *   subs r0, r3, r0
 *   cmp r0, r4
 *   beq .L81e3108_081e30f4
 *   cmp r1, r2
 *   ite ls
 *   subls r0, r3, r2
 *   subhi r0, r1, r2
 *   .L81e3106_081e30f4:
 *   pop {r4, pc}
 *   .L81e3108_081e30f4:
 *   movs r0, #0
 *   b .L81e3106_081e30f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e30f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r0 = a3 - a0;
    if (r0 == r4) {
        return 0;
    }
    if (a1 <= a2) {
        r0 = a3 - a2;
    } else {
        r0 = a1 - a2;
    }
    return r0;
}
