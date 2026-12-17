/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081df606 — S605 CM4 image, flash 0x081DF606, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081df606__081df606.c.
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

uint32_t fn_081df606(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 0x80000000u;
    uint32_t r0 = a0;
    if (r3 < 0x20000000u) {
        r0 = r3;
    }
    return r0;
}
