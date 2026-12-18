/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0821336c — S705 CM4 image, flash 0x0821336C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821336c__0821336c.c.
 *
 * Original disassembly:
 *   cbz r0, .L8213372_0821336c
 *   ldrb r0, [r0, #0xe]
 *   bx lr
 *   .L8213372_0821336c:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0821336c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 == 0) {
        goto L8213372_0821336c;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
L8213372_0821336c:
    return 0xffffffffu;
}
