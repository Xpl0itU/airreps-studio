/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08202e44 — S705 CM4 image, flash 0x08202E44, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08202e44__08202e44.c.
 *
 * Original disassembly:
 *   cmp r0, #0xd
 *   bne .L8202e4c_08202e44
 *   b.w ext_08202e04
 *   .L8202e4c_08202e44:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08202e04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08202e44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0xd)
        goto L8202e4c_08202e44;
    return ext_08202e04(a0, a1, a2, a3);
L8202e4c_08202e44:
    return a0;
}
