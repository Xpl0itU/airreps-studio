/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823ab84 — S605 CM4 image, flash 0x0823AB84, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823ab84__0823ab84.c.
 *
 * Original disassembly:
 *   cbz r0, .L823ab8e_0823ab84
 *   movs r0, #0
 *   str r0, [r1]
 *   str r0, [r2]
 *   bx lr
 *   .L823ab8e_0823ab84:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823ab84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L823ab8e_0823ab84;
    }
    *(uint32_t *)(uintptr_t)a1 = 0;
    *(uint32_t *)(uintptr_t)a2 = 0;
    return 0;
L823ab8e_0823ab84:
    return 0xffffffffu;
}
