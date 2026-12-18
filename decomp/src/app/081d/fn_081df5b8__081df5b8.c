/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081df5b8 — S705 CM4 image, flash 0x081DF5B8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081df5b8__081df5b8.c.
 *
 * Original disassembly:
 *   cmp.w r0, #0x10000000
 *   it lo
 *   addlo.w r0, r0, #-0x80000000
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081df5b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 < 0x10000000u)
        a0 = a0 + 0x80000000u;
    return a0;
}
