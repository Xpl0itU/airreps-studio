/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0822bd0c — S605 CM4 image, flash 0x0822BD0C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822bd0c__0822bd0c.c.
 *
 * Original disassembly:
 *   ldr.w r2, [r0, #0x404]
 *   ldrh.w r1, [r0, #0x400]
 *   b.w ext_0822b9a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b9a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822bd0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x404);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x400);
    return ext_0822b9a0(a0, r1, r2, a3);
}
