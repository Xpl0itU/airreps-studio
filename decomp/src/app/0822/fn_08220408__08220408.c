/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08220408 — S605 CM4 image, flash 0x08220408, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08220408__08220408.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #8
 *   b.w ext_082202a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082202a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220408(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082202a4(a0, 8, a1, a3);
}
