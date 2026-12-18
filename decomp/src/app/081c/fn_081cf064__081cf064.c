/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081cf064 — S705 CM4 image, flash 0x081CF064, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cf064__081cf064.c.
 *
 * Original disassembly:
 *   b.w ext_081cef64
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cef64(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf064(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081cef64(a0, a1, a2, a3);
}
