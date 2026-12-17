/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08236aea — S605 CM4 image, flash 0x08236AEA, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08236aea__08236aea.c.
 *
 * Original disassembly:
 *   cbz r0, .L8236af4_08236aea
 *   mov.w r1, #-1
 *   b.w ext_08306568
 *   .L8236af4_08236aea:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306568(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08236aea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8236af4_08236aea;
    }
    return ext_08306568(a0, 0xffffffffu, a2, a3);
L8236af4_08236aea:
    return a0;
}
