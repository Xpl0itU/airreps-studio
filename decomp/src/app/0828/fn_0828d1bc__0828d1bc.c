/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0828d1bc — S705 CM4 image, flash 0x0828D1BC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828d1bc__0828d1bc.c.
 *
 * Original disassembly:
 *   cbz r0, .L828d1c8_0828d1bc
 *   subs r3, r0, #1
 *   tst r3, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L828d1c8_0828d1bc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828d1bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (r0 != 0) {
        uint32_t r3 = r0 - 1;
        if ((r3 & r0) == 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
    return r0;
}
