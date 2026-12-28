/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_mov_ldr_cmp_itttt__083475ec — S865 CM4 image, flash 0x083475EC, 28 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083475ec__083475ec.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   ldr r0, [r0, #4]
 *   cmp r3, r0
 *   itttt ne
 *   ldrdne.w r2, r3, [r0]
 *   strne r3, [r2, #4]
 *   ldrne r2, [r0]
 *   strne r2, [r3]
 *   ite eq
 *   moveq r0, #0
 *   strdne.w r0, r0, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mov_ldr_cmp_itttt__083475ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r2;

    if (r3 != r0) {
        /* itttt ne */
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0); /* ldrdne.w r2, r3, [r0] */
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r2;
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = r0; /* strdne.w r0, r0, [r0] */
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r0;
    } else {
        r0 = 0;
    }
    return r0;
}
