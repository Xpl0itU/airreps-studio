/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0820cce6 — S605 CM4 image, flash 0x0820CCE6, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820cce6__0820cce6.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   mov r3, r0
 *   cbz r0, .L820ccf6_0820cce6
 *   cbz r1, .L820ccf6_0820cce6
 *   cbz r2, .L820ccf6_0820cce6
 *   pop {r4, r5}
 *   b.w ext_08305718
 *   .L820ccf6_0820cce6:
 *   mov r0, r3
 *   pop {r4, r5}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820cce6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0) {
        return a0;
    }
    return ext_08305718(a0, a1, a2, a0);
}
