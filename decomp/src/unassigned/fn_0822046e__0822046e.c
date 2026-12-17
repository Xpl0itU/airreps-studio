/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0822046e — S605 CM4 image, flash 0x0822046E, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822046e__0822046e.c.
 *
 * Original disassembly:
 *   mov r3, r2
 *   mov r2, r1
 *   movs r1, #1
 *   b.w ext_0821fc3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821fc3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822046e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821fc3c(a0, 1, a1, a2);
}
