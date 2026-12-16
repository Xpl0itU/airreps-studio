/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081df5c6 — S705 CM4 image, flash 0x081DF5C6, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081df5c6__081df5c6.c.
 *
 * Original disassembly:
 *   add.w r3, r0, #-0x80000000
 *   cmp.w r3, #0x20000000
 *   it lo
 *   movlo r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081df5c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 0x80000000u;
    if (r3 < 0x20000000u)
        a0 = r3;
    return a0;
}
