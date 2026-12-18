/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823a79c — S605 CM4 image, flash 0x0823A79C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823a79c__0823a79c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r3, #4
 *   strd.w r2, r3, [r1]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823a79c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a1) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = 4;
    return a0;
}
