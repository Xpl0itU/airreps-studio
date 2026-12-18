/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field_shuffle__08238e90 — S865 CM4 image, flash 0x08238E90, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08238e90__08238e90.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r3, #4
 *   strd.w r2, r3, [r1]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field_shuffle__08238e90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r3 = 4;

    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = r3;
    return a0;
}
