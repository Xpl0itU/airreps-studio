/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082d0c40 — S605 CM4 image, flash 0x082D0C40, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d0c40__082d0c40.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   orr.w r1, r1, #8
 *   b.w ext_082d09f6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d09f6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    uint32_t r1 = a1 | 8;
    return ext_082d09f6(a0, r1, a2, r3);
}
