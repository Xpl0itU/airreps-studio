/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0825e60c — S705 CM4 image, flash 0x0825E60C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825e60c__0825e60c.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #8
 *   b.w ext_0825e57c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825e57c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825e60c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    return ext_0825e57c(8, r1, r2, a3);
}
