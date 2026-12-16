/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0822b1d4 — S705 CM4 image, flash 0x0822B1D4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0822b1d4__0822b1d4.c.
 *
 * Original disassembly:
 *   ldr.w r2, [r0, #0x404]
 *   ldrh.w r1, [r0, #0x400]
 *   b.w ext_0822ae68
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822b1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x404);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x400);
    return ext_0822ae68(a0, r1, r2, a3);
}
