/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082cda4c — S605 CM4 image, flash 0x082CDA4C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cda4c__082cda4c.c.
 *
 * Original disassembly:
 *   movs r1, #2
 *   adds r0, #0xc
 *   b.w ext_083050e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cda4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a1 = 2;
    a0 += 0xc;
    return ext_083050e8(a0, a1, a2, a3);
}
