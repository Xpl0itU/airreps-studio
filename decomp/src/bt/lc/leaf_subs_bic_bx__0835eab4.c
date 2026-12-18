/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_subs_bic_bx__0835eab4 — S865 CM4 image, flash 0x0835EAB4, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0835eab4__0835eab4.c.
 *
 * Original disassembly:
 *   subs r0, r0, r1
 *   bic.w r0, r0, #0xf0000000
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_bic_bx__0835eab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - a1;

    r0 = r0 & ~0xf0000000u;
    return r0;
}
