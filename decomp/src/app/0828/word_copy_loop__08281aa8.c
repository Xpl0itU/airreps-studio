/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__08281aa8 — S865 CM4 image, flash 0x08281AA8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08281aa8__08281aa8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r3, r0, #1
 *   subs r1, #1
 *   adds r0, #0xf
 *   .L8281ab0_08281aa8:
 *   cmp r3, r0
 *   bne .L8281ab6_08281aa8
 *   pop {r4, pc}
 *   .L8281ab6_08281aa8:
 *   ldrb.w r2, [r3, #1]!
 *   ldrb.w r4, [r1, #1]!
 *   eors r2, r4
 *   strb r2, [r3]
 *   b .L8281ab0_08281aa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08281aa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 - 1;
    uint32_t r1 = a1 - 1;
    uint32_t r0 = a0 + 0xf;
    uint32_t r2;
    uint32_t r4;

L8281ab0_08281aa8:
    if (r3 != r0) {
        goto L8281ab6_08281aa8;
    }
    return r0;

L8281ab6_08281aa8:
    r3 = r3 + 1; /* ldrb.w r2, [r3, #1]! */
    r2 = *(uint8_t *)(uintptr_t)r3;
    r1 = r1 + 1; /* ldrb.w r4, [r1, #1]! */
    r4 = *(uint8_t *)(uintptr_t)r1;
    r2 = r2 ^ r4;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    goto L8281ab0_08281aa8;
}
