/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081df22c — S705 CM4 image, flash 0x081DF22C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081df22c__081df22c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movw.w r1, #0xffff
 *   b.w ext_081d0ef6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0ef6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081df22c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0xffff;
    return ext_081d0ef6(a0, r1, r2, a3);
}
