/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082ceaea — S705 CM4 image, flash 0x082CEAEA, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ceaea__082ceaea.c.
 *
 * Original disassembly:
 *   movs r3, #4
 *   orr.w r1, r1, #8
 *   b.w ext_082ce896
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ce896(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ceaea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 4;
    uint32_t r1 = a1 | 8;
    return ext_082ce896(a0, r1, a2, r3);
}
