/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * app_fn_0820e4aa — S865 CM4 image, flash 0x0820E4AA, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0820e4aa__0820e4aa.c.
 *
 * Original disassembly:
 *   b.w ext_08309de0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820e4aa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08309de0(a0, a1, a2, a3);
}
