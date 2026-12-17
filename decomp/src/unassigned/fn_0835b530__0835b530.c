/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0835b530 — S605 CM4 image, flash 0x0835B530, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835b530__0835b530.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   b.w ext_0835d8f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835d8f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835b530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    return ext_0835d8f8(a0, r1, a2, a3);
}
