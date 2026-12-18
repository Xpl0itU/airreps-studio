/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08236af6 — S605 CM4 image, flash 0x08236AF6, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08236af6__08236af6.c.
 *
 * Original disassembly:
 *   cbz r0, .L8236b02_08236af6
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_083053e8
 *   .L8236b02_08236af6:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083053e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08236af6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8236b02_08236af6;
    }
    return ext_083053e8(a0, 0, 0, 0);
L8236b02_08236af6:
    return a0;
}
