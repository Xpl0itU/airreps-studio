/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * struct_init_fields__08364cc4 — S865 CM4 image, flash 0x08364CC4, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08364cc4__08364cc4.c.
 *
 * Original disassembly:
 *   strb r1, [r0, #6]
 *   subs r1, #1
 *   strb r1, [r0, #5]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08364cc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = (uint8_t)r1;
    r1 = r1 - 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) = (uint8_t)r1;
    return a0;
}
