/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 53 seeded input cases (75 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 53 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__08281a86 — S865 CM4 image, flash 0x08281A86, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08281a86__08281a86.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L8281a8a_08281a86:
 *   cmp r2, r1
 *   bne .L8281a90_08281a86
 *   bx lr
 *   .L8281a90_08281a86:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L8281a8a_08281a86
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08281a86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    uint32_t r3;

L8281a8a_08281a86:
    if (r2 != a1) {
        goto L8281a90_08281a86;
    }
    return r0;

L8281a90_08281a86:
    r2 = r2 - 1; /* ldrb.w r3, [r2, #-0x1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1; /* strb.w r3, [r0, #1]! */
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L8281a8a_08281a86;
}
