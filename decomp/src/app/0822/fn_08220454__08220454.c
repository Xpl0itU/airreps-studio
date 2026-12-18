/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08220454 — S605 CM4 image, flash 0x08220454, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08220454__08220454.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r3, #6
 *   movs r1, #4
 *   b.w ext_0821fc3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821fc3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220454(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821fc3c(a0, 4, a1, 6);
}
