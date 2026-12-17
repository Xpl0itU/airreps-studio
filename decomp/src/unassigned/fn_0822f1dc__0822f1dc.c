/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822f1dc — S605 CM4 image, flash 0x0822F1DC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822f1dc__0822f1dc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #9
 *   bl ext_0823e070
 *   cbnz r0, .L822f1ee_0822f1dc
 *   .L822f1e6_0822f1dc:
 *   pop.w {r3, lr}
 *   b.w ext_081d0f3e
 *   .L822f1ee_0822f1dc:
 *   movs r0, #1
 *   b .L822f1e6_0822f1dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823e070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822f1dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 9;
    r0 = ext_0823e070(r0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
L822f1e6_0822f1dc:
    return ext_081d0f3e(r0, a1, a2, a3);
}
