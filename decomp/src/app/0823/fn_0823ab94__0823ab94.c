/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823ab94 — S605 CM4 image, flash 0x0823AB94, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823ab94__0823ab94.c.
 *
 * Original disassembly:
 *   cbz r0, .L823aba2_0823ab94
 *   movs r3, #0
 *   strb.w r3, [r0, #0x34]
 *   str r3, [r0, #0x3c]
 *   mov r0, r3
 *   bx lr
 *   .L823aba2_0823ab94:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823ab94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L823aba2_0823ab94;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x34) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x3c) = 0;
    return 0;
L823aba2_0823ab94:
    return 0xffffffffu;
}
