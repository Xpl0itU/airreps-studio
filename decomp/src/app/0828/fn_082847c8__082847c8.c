/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 56 seeded input cases (72 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 56 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082847c8 — S605 CM4 image, flash 0x082847C8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082847c8__082847c8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x18]
 *   add r1, r0
 *   movs r3, #0xff
 *   .L82847d0_082847c8:
 *   cmp r0, r1
 *   bne .L82847da_082847c8
 *   mvns r0, r3
 *   uxtb r0, r0
 *   pop {r4, pc}
 *   .L82847da_082847c8:
 *   ldrb.w r4, [r0], #1
 *   eors r3, r4
 *   ldrb r3, [r2, r3]
 *   b .L82847d0_082847c8
 *   .word 0x083290ce  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082847c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r2 = 0x083290ce;
    r1 = r1 + r0;
    r3 = 0xff;
L82847d0_082847c8:
    if (r0 != r1)
        goto L82847da_082847c8;
    r0 = ~r3;
    r0 = r0 & 0xffu;
    return r0;
L82847da_082847c8:
    r4 = *(uint8_t *)((uintptr_t)r0);
    r0 = r0 + 1;
    r3 = r3 ^ r4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + r3);
    goto L82847d0_082847c8;
}
