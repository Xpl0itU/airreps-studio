/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08285f98 — S605 CM4 image, flash 0x08285F98, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08285f98__08285f98.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x1c]
 *   mov r3, r0
 *   ldr r0, [r2]
 *   .L8285fa0_08285f98:
 *   cbnz r0, .L8285fa4_08285f98
 *   .L8285fa2_08285f98:
 *   pop {r4, pc}
 *   .L8285fa4_08285f98:
 *   ldrh r4, [r0, #0xc]
 *   ldr r2, [r0]
 *   cmp r4, r1
 *   bne .L8285fb2_08285f98
 *   ldrh r4, [r0, #0x10]
 *   cmp r4, r3
 *   beq .L8285fa2_08285f98
 *   .L8285fb2_08285f98:
 *   mov r0, r2
 *   b .L8285fa0_08285f98
 *   .word 0x142413c5  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08285f98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r2 = 0x142413c5;
    r3 = r0;
    r0 = *(uint32_t *)(uintptr_t)r2;
L8285fa0_08285f98:
    if (r0 != 0)
        goto L8285fa4_08285f98;
L8285fa2_08285f98:
    return r0;
L8285fa4_08285f98:
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
    r2 = *(uint32_t *)(uintptr_t)r0;
    if (r4 != r1)
        goto L8285fb2_08285f98;
    r4 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
    if (r4 == r3)
        goto L8285fa2_08285f98;
L8285fb2_08285f98:
    r0 = r2;
    goto L8285fa0_08285f98;
}
