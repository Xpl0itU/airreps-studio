/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_0822b1f4 — S865 CM4 image, flash 0x0822B1F4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0822b1f4__0822b1f4.c.
 *
 * Original disassembly:
 *   ldr.w r2, [r0, #0x404]
 *   ldrh.w r1, [r0, #0x400]
 *   b.w ext_0822ae88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae88(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0822b1f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x404);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x400);

    return ext_0822ae88(a0, r1, r2, a3);
}
