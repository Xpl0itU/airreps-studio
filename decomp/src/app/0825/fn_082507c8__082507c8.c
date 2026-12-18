/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082507c8 — S605 CM4 image, flash 0x082507C8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082507c8__082507c8.c.
 *
 * Original disassembly:
 *   cbz r0, .L82507d2_082507c8
 *   adds r1, #3
 *   bic.w r1, r1, #3
 *   add r0, r1
 *   .L82507d2_082507c8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082507c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 != 0) {
        r1 = r1 + 3;
        r1 = r1 & ~(uint32_t)3;
        r0 = r0 + r1;
    }
    return r0;
}
