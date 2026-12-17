/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834b818 — S605 CM4 image, flash 0x0834B818, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834b818__0834b818.c.
 *
 * Original disassembly:
 *   ldr r0, [r0, #8]
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834b818(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r0 = ((r0 & 0x000000ffu) << 24) |
         ((r0 & 0x0000ff00u) << 8) |
         ((r0 & 0x00ff0000u) >> 8) |
         ((r0 & 0xff000000u) >> 24);
    return r0;
}
