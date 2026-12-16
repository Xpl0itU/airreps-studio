/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825673c — S705 CM4 image, flash 0x0825673C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825673c__0825673c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0825fd84
 *   cbz r0, .L8256750_0825673c
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08256594
 *   .L8256750_0825673c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08256594(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825fd84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825673c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4;
    r4 = r0;
    r0 = ext_0825fd84(r0, r1, r2, r3);
    if (r0 == 0) {
        return r0;
    }
    r0 = r4;
    return ext_08256594(r0, r1, r2, r3);
}
