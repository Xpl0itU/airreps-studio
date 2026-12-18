/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082ea784 — S605 CM4 image, flash 0x082EA784, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ea784__082ea784.c.
 *
 * Original disassembly:
 *   mvn.w r3, #0x80000000
 *   sdiv.w r0, r3, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ea784(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r3 = ~(int32_t)0x80000000;
    (void)a1;
    (void)a2;
    (void)a3;
    return (uint32_t)(r3 / (int32_t)a0);
}
