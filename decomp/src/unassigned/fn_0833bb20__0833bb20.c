/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0833bb20 — S605 CM4 image, flash 0x0833BB20, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833bb20__0833bb20.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_08339c30
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08339c30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833bb20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08339c30(a0, 0, 0, 0);
}
