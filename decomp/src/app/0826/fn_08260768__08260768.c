/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08260768 — S605 CM4 image, flash 0x08260768, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08260768__08260768.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #8
 *   b.w ext_082606d8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082606d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08260768(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082606d8(8u, a0, a1, a3);
}
