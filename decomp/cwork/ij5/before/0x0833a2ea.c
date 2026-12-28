/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_bic_rev_bx__0833a2ea — S865 CM4 image, flash 0x0833A2EA, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0833a2ea__0833a2ea.c.
 *
 * Original disassembly:
 *   bic.w r0, r0, #0x8000000
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_bic_rev_bx__0833a2ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & ~0x08000000u;

    /* rev r0, r0 — byte reverse */
    r0 = ((r0 & 0x000000ffu) << 24) | ((r0 & 0x0000ff00u) << 8) |
         ((r0 & 0x00ff0000u) >> 8) | ((r0 & 0xff000000u) >> 24);
    return r0;
}
