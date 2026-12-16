/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833f724 — S705 CM4 image, flash 0x0833F724, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833f724__0833f724.c.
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

uint32_t fn_0833f724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r3 != r0) {
        uint32_t r2 = *(uint32_t *)(uintptr_t)r0;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
        r2 = *(uint32_t *)(uintptr_t)r0;
        *(uint32_t *)(uintptr_t)r3 = r2;
        *(uint32_t *)(uintptr_t)r0 = r0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r0;
    } else {
        r0 = 0;
    }
    return r0;
}
