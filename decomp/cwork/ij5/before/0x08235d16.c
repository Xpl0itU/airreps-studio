/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * field8_store_off0xe1__08235d16 — S865 CM4 image, flash 0x08235D16, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08235d16__08235d16.c.
 *
 * Original disassembly:
 *   strb.w r1, [r0, #0xe1]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off0xe1__08235d16(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe1) = (uint8_t)a1;
    return a0;
}
