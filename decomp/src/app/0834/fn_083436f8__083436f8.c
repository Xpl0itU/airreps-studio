/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083436f8 — S705 CM4 image, flash 0x083436F8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083436f8__083436f8.c.
 *
 * Original disassembly:
 *   movw.w r3, #0x9c4
 *   udiv.w r3, r0, r3
 *   lsls r3, r3, #1
 *   uxth r3, r3
 *   cmp r3, #1
 *   itte hi
 *   subhi r3, #2
 *   uxthhi r0, r3
 *   movls r0, #0
 *   cmp r0, r1
 *   it hs
 *   movhs r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083436f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x9c4;
    r3 = a0 / r3;
    r3 <<= 1;
    r3 &= 0xffffu;
    uint32_t r0;
    if (r3 > 1) {
        r3 -= 2;
        r0 = r3 & 0xffffu;
    } else {
        r0 = 0;
    }
    if (r0 >= a1)
        r0 = a1;
    return r0;
}
