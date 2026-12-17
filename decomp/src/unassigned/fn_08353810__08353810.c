/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08353810 — S605 CM4 image, flash 0x08353810, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08353810__08353810.c.
 *
 * Original disassembly:
 *   add.w r1, r0, #0x38
 *   adds r0, #0x70
 *   b.w ext_0835a6bc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835a6bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08353810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 + 0x38;
    uint32_t r0 = a0 + 0x70;

    return ext_0835a6bc(r0, r1, a2, a3);
}
