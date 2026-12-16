/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0821a52c — S705 CM4 image, flash 0x0821A52C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821a52c__0821a52c.c.
 *
 * Original disassembly:
 *   cbz r0, .L821a532_0821a52c
 *   b.w ext_0821a468
 *   .L821a532_0821a52c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a468(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821a52c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return ext_0821a468(a0, a1, a2, a3);
    }
    return a0;
}
