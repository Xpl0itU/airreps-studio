/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828f31c — S605 CM4 image, flash 0x0828F31C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828f31c__0828f31c.c.
 *
 * Original disassembly:
 *   cbz r0, .L828f328_0828f31c
 *   subs r3, r0, #1
 *   tst r3, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L828f328_0828f31c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828f31c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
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
