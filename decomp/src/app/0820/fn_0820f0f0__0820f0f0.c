/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0820f0f0 — S605 CM4 image, flash 0x0820F0F0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820f0f0__0820f0f0.c.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   it hs
 *   movhs r0, #0xf
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820f0f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 >= 0xfu) {
        a0 = 0xfu;
    }
    return a0;
}
