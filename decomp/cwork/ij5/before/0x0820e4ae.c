/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_0820e4ae — S865 CM4 image, flash 0x0820E4AE, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0820e4ae__0820e4ae.c.
 *
 * Original disassembly:
 *   b.w ext_083056a8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820e4ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_083056a8(a0, a1, a2, a3);
}
