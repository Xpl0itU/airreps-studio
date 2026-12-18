/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_ldrd_mov_umull__083611d8 — S865 CM4 image, flash 0x083611D8, 22 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083611d8__083611d8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r0, r4, [r0]
 *   mov r3, r1
 *   umull.w r0, r1, r0, r1
 *   mla.w r1, r3, r4, r1
 *   strd.w r0, r1, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_ldrd_mov_umull__083611d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = a1;
    uint32_t r1 = a1;
    uint64_t prod;

    prod = (uint64_t)r0 * (uint64_t)r1; /* umull.w r0, r1, r0, r1 */
    r0 = (uint32_t)prod;
    r1 = (uint32_t)(prod >> 32);
    r1 = r3 * r4 + r1; /* mla.w r1, r3, r4, r1 */
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r1;
    return r0;
}
