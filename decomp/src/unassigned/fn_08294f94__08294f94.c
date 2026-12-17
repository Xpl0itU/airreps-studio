/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08294f94 — S605 CM4 image, flash 0x08294F94, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08294f94__08294f94.c.
 *
 * Original disassembly:
 *   movs r0, #0x13
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08294f94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 0x13;
}
