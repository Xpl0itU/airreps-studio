/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833fe94 — S705 CM4 image, flash 0x0833FE94, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833fe94__0833fe94.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb.w r0, [r3, #0x154]
 *   ands.w r0, r0, #0x88
 *   beq .L833feae_0833fe94
 *   ldr.w r3, [r3, #0x22c]
 *   ldrb.w r0, [r3, #0x18a]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L833feae_0833fe94:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833fe94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x154);
    r0 &= 0x88;
    if (r0 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x22c);
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x18a);
        if (r0 != 0) {
            r0 = 1;
        }
    }
    return r0;
}
