/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fbbc8 — S605 CM4 image, flash 0x081FBBC8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbbc8__081fbbc8.c.
 *
 * Original disassembly:
 *   ldrb r3, [r1, #4]
 *   cmp r3, #0x40
 *   beq .L81fbbd6_081fbbc8
 *   ldr r3, [r1, #0xc]
 *   cbz r3, .L81fbbda_081fbbc8
 *   ldrb r3, [r1, #0x10]
 *   cbz r3, .L81fbbda_081fbbc8
 *   .L81fbbd6_081fbbc8:
 *   b.w ext_081fb3d4
 *   .L81fbbda_081fbbc8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb3d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fbbc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
    if (r3 == 0x40) goto L81fbbd6_081fbbc8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0xc);
    if (r3 == 0) goto L81fbbda_081fbbc8;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
    if (r3 == 0) goto L81fbbda_081fbbc8;
L81fbbd6_081fbbc8:
    return ext_081fb3d4(a0, a1, a2, r3);
L81fbbda_081fbbc8:
    return a0;
}
