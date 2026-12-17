/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08226948 — S605 CM4 image, flash 0x08226948, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08226948__08226948.c.
 *
 * Original disassembly:
 *   cbz r0, .L8226952_08226948
 *   mov.w r1, #-1
 *   b.w ext_08306568
 *   .L8226952_08226948:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306568(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08226948(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 == 0) {
        goto L8226952_08226948;
    }
    r1 = 0xffffffffu;
    return ext_08306568(r0, r1, a2, a3);
L8226952_08226948:
    return r0;
}
