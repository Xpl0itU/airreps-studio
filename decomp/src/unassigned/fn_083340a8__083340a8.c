/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083340a8 — S705 CM4 image, flash 0x083340A8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083340a8__083340a8.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r2]
 *   ldr r1, [r3]
 *   ldr r3, [pc, #0x18]
 *   cbnz r1, .L83340ba_083340a8
 *   mov.w r2, #-1
 *   .L83340b6_083340a8:
 *   str r2, [r3]
 *   bx lr
 *   .L83340ba_083340a8:
 *   ldr r2, [r2]
 *   ldr r2, [r2, #0xc]
 *   ldr r2, [r2]
 *   b .L83340b6_083340a8
 *   .word 0x1420b49c  @ pool +0x1c
 *   .word 0x1420b61c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083340a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1, r2, r3;
    r2 = 0x1420b49c;
    r3 = *(uint32_t *)(uintptr_t)r2;
    r1 = *(uint32_t *)(uintptr_t)r3;
    r3 = 0x1420b61c;
    if (r1 != 0) goto L83340ba_083340a8;
    r2 = 0xffffffffu;
L83340b6_083340a8:
    *(uint32_t *)(uintptr_t)r3 = r2;
    return a0;
L83340ba_083340a8:
    r2 = *(uint32_t *)(uintptr_t)r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0xc);
    r2 = *(uint32_t *)(uintptr_t)r2;
    goto L83340b6_083340a8;
}
