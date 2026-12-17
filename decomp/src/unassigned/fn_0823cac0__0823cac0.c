/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823cac0 — S605 CM4 image, flash 0x0823CAC0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823cac0__0823cac0.c.
 *
 * Original disassembly:
 *   movs r2, #0x58
 *   movs r1, #0
 *   b.w ext_08264998
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823cac0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08264998(a0, 0, 0x58, a3);
}
