/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d0ec4 — S705 CM4 image, flash 0x081D0EC4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d0ec4__081d0ec4.c.
 *
 * Original disassembly:
 *   movs r2, #0x84
 *   movs r1, #0
 *   b.w ext_08262838
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0ec4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08262838(a0, 0, 0x84, a3);
}
