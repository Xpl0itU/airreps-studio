/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082021f6 — S605 CM4 image, flash 0x082021F6, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082021f6__082021f6.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   b.w ext_08202048
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08202048(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082021f6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 0;
    return ext_08202048(r0, r1, r2, r3);
}
