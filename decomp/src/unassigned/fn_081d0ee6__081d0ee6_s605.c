/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d0ee6 — S605 CM4 image, flash 0x081D0EE6, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d0ee6__081d0ee6.c.
 *
 * Original disassembly:
 *   b.w ext_081d134c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d134c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0ee6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d134c(a0, a1, a2, a3);
}
