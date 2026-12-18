/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_08283798 — S865 CM4 image, flash 0x08283798, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08283798__08283798.c.
 *
 * Original disassembly:
 *   b.w ext_081fc7c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08283798(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081fc7c8(a0, a1, a2, a3);
}
