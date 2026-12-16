/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082cdbb4 — S705 CM4 image, flash 0x082CDBB4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cdbb4__082cdbb4.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   b.w ext_08301ba8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cdbb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = *(uint32_t *)(uintptr_t)a0;
    return ext_08301ba8(a0, a1, a2, a3);
}
