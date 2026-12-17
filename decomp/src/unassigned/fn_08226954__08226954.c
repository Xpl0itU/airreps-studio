/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08226954 — S605 CM4 image, flash 0x08226954, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08226954__08226954.c.
 *
 * Original disassembly:
 *   cbz r0, .L8226960_08226954
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_083053e8
 *   .L8226960_08226954:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083053e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08226954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 == 0) {
        goto L8226960_08226954;
    }
    r3 = 0;
    r2 = r3;
    r1 = r3;
    return ext_083053e8(r0, r1, r2, r3);
L8226960_08226954:
    return r0;
}
