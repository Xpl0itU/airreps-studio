/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08220230 — S605 CM4 image, flash 0x08220230, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08220230__08220230.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #1
 *   b.w ext_0821f808
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f808(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821f808(a0, 1, a1, a3);
}
