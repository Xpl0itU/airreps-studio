/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082cb8cc — S705 CM4 image, flash 0x082CB8CC, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cb8cc__082cb8cc.c.
 *
 * Original disassembly:
 *   adds r0, #0x1c
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cb8cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return a0 + 0x1c;
}
