/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 113 seeded input cases (15 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__083056a8 — S865 CM4 image, flash 0x083056A8, 28 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083056a8__083056a8.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   subs r1, #1
 *   movs r4, #0
 *   .L83056ae_083056a8:
 *   cmp r2, r4
 *   bne .L83056b6_083056a8
 *   movs r0, #0
 *   b .L83056c2_083056a8
 *   .L83056b6_083056a8:
 *   ldrb r3, [r0, r4]
 *   adds r4, #1
 *   ldrb r5, [r1, r4]
 *   cmp r3, r5
 *   beq .L83056ae_083056a8
 *   subs r0, r3, r5
 *   .L83056c2_083056a8:
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__083056a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1 - 1;
    uint32_t r4 = 0;
    uint32_t r0 = a0;
    uint32_t r3;
    uint32_t r5;

L83056ae_083056a8:
    if (a2 == r4) {
        r0 = 0;
        goto L83056c2_083056a8;
    }

L83056b6_083056a8:
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r4 = r4 + 1;
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r4);
    if (r3 == r5) {
        goto L83056ae_083056a8;
    }
    r0 = r3 - r5;

L83056c2_083056a8:
    return r0;
}
