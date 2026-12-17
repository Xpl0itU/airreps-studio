/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823f432 — S605 CM4 image, flash 0x0823F432, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823f432__0823f432.c.
 *
 * Original disassembly:
 *   movs r0, #1
 *   b.w ext_0823f408
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823f408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823f432(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0823f408(1, a1, a2, a3);
}
