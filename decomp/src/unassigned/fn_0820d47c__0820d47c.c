/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0820d47c — S605 CM4 image, flash 0x0820D47C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820d47c__0820d47c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #1
 *   b.w ext_0820d358
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820d358(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820d47c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0820d358(a0, 1, 0, a3);
}
