/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08253c10 — S605 CM4 image, flash 0x08253C10, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08253c10__08253c10.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r2, r3
 *   b.w ext_08253b7c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253b7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = r3;
    return ext_08253b7c(a0, a1, r2, r3);
}
