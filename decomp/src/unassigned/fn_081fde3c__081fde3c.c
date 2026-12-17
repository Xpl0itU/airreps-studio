/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fde3c — S605 CM4 image, flash 0x081FDE3C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fde3c__081fde3c.c.
 *
 * Original disassembly:
 *   movs r1, #2
 *   movs r0, #4
 *   b.w ext_08305088
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305088(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fde3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 2;
    uint32_t r0 = 4;
    return ext_08305088(r0, r1, a2, a3);
}
