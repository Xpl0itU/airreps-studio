/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827fe80 — S605 CM4 image, flash 0x0827FE80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827fe80__0827fe80.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r3, r0, #1
 *   subs r1, #1
 *   adds r0, #0xf
 *   .L827fe88_0827fe80:
 *   cmp r3, r0
 *   bne .L827fe8e_0827fe80
 *   pop {r4, pc}
 *   .L827fe8e_0827fe80:
 *   ldrb.w r2, [r3, #1]!
 *   ldrb.w r4, [r1, #1]!
 *   eors r2, r4
 *   strb r2, [r3]
 *   b .L827fe88_0827fe80
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827fe80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3 = a0 - 1;
    r1 = r1 - 1;
    r0 = r0 + 0xf;
L827fe88_0827fe80:
    if (r3 != r0) {
        goto L827fe8e_0827fe80;
    }
    return r0;
L827fe8e_0827fe80:
    r3 = r3 + 1;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    r1 = r1 + 1;
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r1);
    r2 = r2 ^ r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3) = (uint8_t)r2;
    goto L827fe88_0827fe80;
}
