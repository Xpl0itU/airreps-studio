/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fde00 — S605 CM4 image, flash 0x081FDE00, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fde00__081fde00.c.
 *
 * Original disassembly:
 *   movs r0, #0x45
 *   b.w ext_08305488
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305488(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fde00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x45u;
    return ext_08305488(r0, a1, a2, a3);
}
