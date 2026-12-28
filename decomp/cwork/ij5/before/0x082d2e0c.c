/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * struct_init_fields__082d2e0c — S865 CM4 image, flash 0x082D2E0C, 10 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_082d2e0c__082d2e0c.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb r3, [r0]
 *   strb r1, [r0, #0x10]
 *   str r2, [r0, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__082d2e0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;

    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint8_t)a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a2;
    return a0;
}
