/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field64_store_off0xf0__08235d34 — S865 CM4 image, flash 0x08235D34, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08235d34__08235d34.c.
 *
 * Original disassembly:
 *   strd.w r1, r2, [r0, #0xf0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field64_store_off0xf0__08235d34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xf0) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xf4) = a2;
    return a0;
}
