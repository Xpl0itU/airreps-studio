/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08332092 — S705 CM4 image, flash 0x08332092, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08332092__08332092.c.
 *
 * Original disassembly:
 *   bic.w r0, r0, #0x8000000
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08332092(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & ~0x8000000u;
    r0 = ((r0 & 0xffu) << 24) | ((r0 & 0xff00u) << 8) |
         ((r0 & 0xff0000u) >> 8) | ((r0 & 0xff000000u) >> 24);
    return r0;
}
