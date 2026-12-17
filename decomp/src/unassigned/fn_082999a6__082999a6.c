/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082999a6 — S605 CM4 image, flash 0x082999A6, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082999a6__082999a6.c.
 *
 * Original disassembly:
 *   movs r3, #0xc
 *   strh r3, [r2]
 *   strb r0, [r2, #0xa]
 *   strb r1, [r2, #0xb]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082999a6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xcu;
    *(uint16_t *)(uintptr_t)a2 = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xa) = (uint8_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xb) = (uint8_t)a1;
    return a0;
}
