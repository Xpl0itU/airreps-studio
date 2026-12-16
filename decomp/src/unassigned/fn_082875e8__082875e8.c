/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082875e8 — S705 CM4 image, flash 0x082875E8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082875e8__082875e8.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r1, #0x10
 *   b.w ext_082875a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082875a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082875e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    return ext_082875a4(a0, 0x10, r2, a3);
}
