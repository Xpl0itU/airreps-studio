/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835c98a — S605 CM4 image, flash 0x0835C98A, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835c98a__0835c98a.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r1
 *   mov r4, r2
 *   bl ext_0835c85c
 *   adds r4, #9
 *   add r0, r4
 *   rsb.w r5, r5, #3
 *   uxth r0, r0
 *   lsls r0, r5
 *   adds r0, #8
 *   uxth r0, r0
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835c85c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c98a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a2;
    uint32_t r0 = ext_0835c85c(a0, a1, a2, a3);
    r4 = r4 + 9;
    r0 = r0 + r4;
    r5 = 3 - r5;
    r0 = (uint32_t)(uint16_t)r0;
    {
        uint32_t s = r5 & 0xff;
        r0 = (s >= 32) ? 0 : (r0 << s);
    }
    r0 = r0 + 8;
    r0 = (uint32_t)(uint16_t)r0;
    return r0;
}
