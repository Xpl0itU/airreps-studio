/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082348f4 — S605 CM4 image, flash 0x082348F4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082348f4__082348f4.c.
 *
 * Original disassembly:
 *   cmp.w r3, r1, lsl #1
 *   blo .L82348fe_082348f4
 *   b.w ext_082341f4
 *   .L82348fe_082348f4:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082341f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082348f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a3 < (a1 << 1)) {
        return 0xffffffffu;
    }
    return ext_082341f4(a0, a1, a2, a3);
}
