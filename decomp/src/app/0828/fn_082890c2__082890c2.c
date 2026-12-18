/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082890c2 — S605 CM4 image, flash 0x082890C2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082890c2__082890c2.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0x44
 *   subs r0, #0x2c
 *   b.w ext_0828ad60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828ad60(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082890c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0828ad60(a0 - 0x2c, 0x44, 0, a3);
}
