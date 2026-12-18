/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08241794 — S705 CM4 image, flash 0x08241794, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08241794__08241794.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bne .L824179e_08241794
 *   movs r0, #0
 *   b.w ext_08241770
 *   .L824179e_08241794:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241770(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241794(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 1) {
        return ext_08241770(0, a1, a2, a3);
    }
L824179e_08241794:
    return a0;
}
