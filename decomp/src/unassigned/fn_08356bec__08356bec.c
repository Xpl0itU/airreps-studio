/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08356bec — S705 CM4 image, flash 0x08356BEC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356bec__08356bec.c.
 *
 * Original disassembly:
 *   subs r0, r0, r1
 *   bic.w r0, r0, #0xf0000000
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356bec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = a0 - a1;
    a0 = a0 & ~(uint32_t)0xf0000000;
    return a0;
}
