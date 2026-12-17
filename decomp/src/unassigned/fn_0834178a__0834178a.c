/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834178a — S605 CM4 image, flash 0x0834178A, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834178a__0834178a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0833eb5c
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833eb5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834178a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0833eb5c(a0, a1, a2, a3);
}
