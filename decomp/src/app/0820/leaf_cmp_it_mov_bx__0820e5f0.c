/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_cmp_it_mov_bx__0820e5f0 — S865 CM4 image, flash 0x0820E5F0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0820e5f0__0820e5f0.c.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   it hs
 *   movhs r0, #0xf
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_mov_bx__0820e5f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 >= 0xf) {
        a0 = 0xf;
    }
    return a0;
}
