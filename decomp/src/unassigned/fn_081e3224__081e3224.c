/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e3224 — S605 CM4 image, flash 0x081E3224, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e3224__081e3224.c.
 *
 * Original disassembly:
 *   uxth r2, r1
 *   movs r1, #1
 *   b.w ext_081cbec0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cbec0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e3224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 & 0xffff;
    uint32_t r1 = 1;
    return ext_081cbec0(a0, r1, r2, a3);
}
