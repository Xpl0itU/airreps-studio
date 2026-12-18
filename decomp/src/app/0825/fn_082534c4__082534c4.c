/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082534c4 — S705 CM4 image, flash 0x082534C4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082534c4__082534c4.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xf
 *   mov r0, r2
 *   b.w ext_082527c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082534c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0xf;
    uint32_t r0 = r2;
    return ext_082527c0(r0, r1, r2, a3);
}
