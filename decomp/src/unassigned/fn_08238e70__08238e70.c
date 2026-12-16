/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08238e70 — S705 CM4 image, flash 0x08238E70, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08238e70__08238e70.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r3, #4
 *   strd.w r2, r3, [r1]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08238e70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)a1 = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = 4u;
    return a0;
}
