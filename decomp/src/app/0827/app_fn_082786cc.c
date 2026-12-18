/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * app_fn_082786cc — S865 CM4 image, flash 0x082786CC, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_082786cc__082786cc.c.
 *
 * Original disassembly:
 *   b.w ext_08277e78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277e78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082786cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08277e78(a0, a1, a2, a3);
}
