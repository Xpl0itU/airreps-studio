/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08260772 — S605 CM4 image, flash 0x08260772, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08260772__08260772.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #4
 *   b.w ext_082606d8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082606d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08260772(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082606d8(4u, a0, a1, a3);
}
