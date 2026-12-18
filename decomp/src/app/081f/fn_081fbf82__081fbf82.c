/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fbf82 — S605 CM4 image, flash 0x081FBF82, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbf82__081fbf82.c.
 *
 * Original disassembly:
 *   mov r3, r2
 *   mov r2, r1
 *   b.w ext_081fbf62
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fbf62(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fbf82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r2 = a1;
    return ext_081fbf62(a0, a1, r2, r3);
}
