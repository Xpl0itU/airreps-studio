/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833795c — S705 CM4 image, flash 0x0833795C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833795c__0833795c.c.
 *
 * Original disassembly:
 *   movs r2, #3
 *   movs r1, #0
 *   movs r0, #1
 *   b.w ext_08335a28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08335a28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833795c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08335a28(1, 0, 3, a3);
}
