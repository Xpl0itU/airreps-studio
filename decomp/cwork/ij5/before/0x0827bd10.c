/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_subs_it_mov_bx__0827bd10 — S865 CM4 image, flash 0x0827BD10, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0827bd10__0827bd10.c.
 *
 * Original disassembly:
 *   subs r0, #9
 *   it ne
 *   movne r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_it_mov_bx__0827bd10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = a0 - 9u;
    if (a0 != 0u) {
        a0 = 1u;
    }
    return a0;
}
