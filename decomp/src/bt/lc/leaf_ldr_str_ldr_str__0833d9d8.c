/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_ldr_str_ldr_str__0833d9d8 — S865 CM4 image, flash 0x0833D9D8, 22 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0833d9d8__0833d9d8.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #4]
 *   str r3, [r1, #4]
 *   ldr r2, [r3, #8]
 *   str r2, [r1, #8]
 *   str r1, [r2, #4]
 *   str r1, [r3, #8]
 *   str r0, [r1, #0x10]
 *   ldr r3, [r0]
 *   adds r3, #1
 *   str r3, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_str_ldr_str__0833d9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r2;

    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = r3;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10) = a0;
    r3 = *(uint32_t *)(uintptr_t)a0;
    r3 = r3 + 1;
    *(uint32_t *)(uintptr_t)a0 = r3;
    return a0;
}
