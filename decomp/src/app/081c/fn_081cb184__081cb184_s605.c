/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081cb184 — S605 CM4 image, flash 0x081CB184, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cb184__081cb184.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   .L81cb186_081cb184:
 *   ldrb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L81cb186_081cb184
 *   subs r0, r3, r0
 *   subs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cb184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a0;
    uint32_t r2;
L81cb186_081cb184:
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    r3 += 1;
    if (r2 != 0)
        goto L81cb186_081cb184;
    r0 = r3 - r0;
    r0 -= 1;
    return r0;
}
