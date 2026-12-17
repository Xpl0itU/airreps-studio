/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08285f3c — S605 CM4 image, flash 0x08285F3C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08285f3c__08285f3c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x14]
 *   mov r3, r0
 *   ldr r0, [r2]
 *   .L8285f42_08285f3c:
 *   cbnz r0, .L8285f46_08285f3c
 *   .L8285f44_08285f3c:
 *   bx lr
 *   .L8285f46_08285f3c:
 *   ldrh r1, [r0, #0xe]
 *   ldr r2, [r0]
 *   cmp r1, r3
 *   beq .L8285f44_08285f3c
 *   mov r0, r2
 *   b .L8285f42_08285f3c
 *   .word 0x142413c5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08285f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0x142413c5;
    r3 = r0;
    r0 = *(uint32_t *)(uintptr_t)r2;
L8285f42_08285f3c:
    if (r0 != 0)
        goto L8285f46_08285f3c;
L8285f44_08285f3c:
    return r0;
L8285f46_08285f3c:
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    r2 = *(uint32_t *)(uintptr_t)r0;
    if (r1 == r3)
        goto L8285f44_08285f3c;
    r0 = r2;
    goto L8285f42_08285f3c;
}
