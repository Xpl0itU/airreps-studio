/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08257ba8 — S705 CM4 image, flash 0x08257BA8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08257ba8__08257ba8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0825b148
 *   cbz r0, .L8257bc2_08257ba8
 *   subs r4, r0, #2
 *   it ne
 *   movne r4, #1
 *   .L8257bb6_08257ba8:
 *   bl ext_0825b138
 *   orr.w r0, r0, r4, lsl #4
 *   uxtb r0, r0
 *   pop {r4, pc}
 *   .L8257bc2_08257ba8:
 *   movs r4, #2
 *   b .L8257bb6_08257ba8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257ba8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4;
    r0 = ext_0825b148(r0, r1, r2, r3);
    if (r0 == 0) {
        r4 = 2;
    } else {
        r4 = r0 - 2;
        if (r4 != 0) {
            r4 = 1;
        }
    }
    r0 = ext_0825b138(r0, r1, r2, r3);
    r0 = (r0 | (r4 << 4)) & 0xff;
    return r0;
}
