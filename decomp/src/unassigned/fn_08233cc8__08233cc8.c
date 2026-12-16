/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08233cc8 — S705 CM4 image, flash 0x08233CC8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08233cc8__08233cc8.c.
 *
 * Original disassembly:
 *   cmp.w r3, r1, lsl #1
 *   blo .L8233cd2_08233cc8
 *   b.w ext_082335c8
 *   .L8233cd2_08233cc8:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082335c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 < (a1 << 1))
        goto L8233cd2_08233cc8;
    return ext_082335c8(a0, a1, a2, a3);
L8233cd2_08233cc8:
    return 0xffffffffu;
}
