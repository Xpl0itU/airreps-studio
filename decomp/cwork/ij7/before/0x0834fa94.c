/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field32_load_off8__0834fa94 — S865 CM4 image, flash 0x0834FA94, 6 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0834fa94__0834fa94.c.
 *
 * Original disassembly:
 *   ldr r0, [r0, #8]
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off8__0834fa94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);

    return __builtin_bswap32(r0);
}
