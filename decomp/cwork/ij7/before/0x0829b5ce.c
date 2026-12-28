/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field_shuffle__0829b5ce — S865 CM4 image, flash 0x0829B5CE, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0829b5ce__0829b5ce.c.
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

uint32_t field_shuffle__0829b5ce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xc;

    *(uint16_t *)((uint8_t *)(uintptr_t)a2 + 0) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xa) = (uint8_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xb) = (uint8_t)a1;
    return a0;
}
