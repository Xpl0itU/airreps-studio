/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08220466 — S605 CM4 image, flash 0x08220466, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08220466__08220466.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #1
 *   b.w ext_082202a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082202a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220466(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082202a4(a0, 1, a1, a3);
}
