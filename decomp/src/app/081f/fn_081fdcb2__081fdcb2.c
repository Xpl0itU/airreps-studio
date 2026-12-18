/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fdcb2 — S605 CM4 image, flash 0x081FDCB2, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdcb2__081fdcb2.c.
 *
 * Original disassembly:
 *   b.w ext_08305228
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305228(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdcb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08305228(a0, a1, a2, a3);
}
