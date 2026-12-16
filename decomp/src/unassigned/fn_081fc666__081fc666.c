/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081fc666 — S705 CM4 image, flash 0x081FC666, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fc666__081fc666.c.
 *
 * Original disassembly:
 *   movs r2, #3
 *   movs r1, #0
 *   movs r0, #1
 *   b.w ext_08301768
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301768(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc666(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 3;
    uint32_t r1 = 0;
    uint32_t r0 = 1;
    return ext_08301768(r0, r1, r2, a3);
}
