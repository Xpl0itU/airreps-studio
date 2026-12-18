/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08283e38 — S705 CM4 image, flash 0x08283E38, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08283e38__08283e38.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x1c]
 *   mov r3, r0
 *   ldr r0, [r2]
 *   .L8283e40_08283e38:
 *   cbnz r0, .L8283e44_08283e38
 *   .L8283e42_08283e38:
 *   pop {r4, pc}
 *   .L8283e44_08283e38:
 *   ldrh r4, [r0, #0xc]
 *   ldr r2, [r0]
 *   cmp r4, r1
 *   bne .L8283e52_08283e38
 *   ldrh r4, [r0, #0x10]
 *   cmp r4, r3
 *   beq .L8283e42_08283e38
 *   .L8283e52_08283e38:
 *   mov r0, r2
 *   b .L8283e40_08283e38
 *   .word 0x142413e5  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283e38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142413e5;
    uint32_t r3 = a0;
    uint32_t r4;
    uint32_t r2;
L8283e40_08283e38:
    if (r0 == 0)
        goto L8283e42_08283e38;
L8283e44_08283e38:
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    if (r4 != a1)
        goto L8283e52_08283e38;
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
    if (r4 == r3)
        goto L8283e42_08283e38;
L8283e52_08283e38:
    r0 = r2;
    goto L8283e40_08283e38;
L8283e42_08283e38:
    return r0;
}
