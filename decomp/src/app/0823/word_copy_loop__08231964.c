/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__08231964 — S865 CM4 image, flash 0x08231964, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08231964__08231964.c.
 *
 * Original disassembly:
 *   subs r2, r0, #1
 *   .L8231966_08231964:
 *   ldrb.w r3, [r2, #1]!
 *   cbnz r3, .L8231970_08231964
 *   strb r3, [r0]
 *   bx lr
 *   .L8231970_08231964:
 *   cmp r3, r1
 *   it ne
 *   strbne.w r3, [r0], #1
 *   b .L8231966_08231964
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08231964(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 1;
    uint32_t r0 = a0;
    uint32_t r3;

L8231966_08231964:
    r2 = r2 + 1; /* ldrb.w r3, [r2, #1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    if (r3 != 0) {
        goto L8231970_08231964;
    }
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    return r0;

L8231970_08231964:
    if (r3 != a1) {
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3; /* strbne.w r3, [r0], #1 */
        r0 = r0 + 1;
    }
    goto L8231966_08231964;
}
