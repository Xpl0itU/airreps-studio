/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d344a — S705 CM4 image, flash 0x081D344A, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d344a__081d344a.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xf
 *   movw.w r0, #0x32e
 *   b.w ext_081d11ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d344a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d11ec(0x32e, 0xf, 0, a3);
}
