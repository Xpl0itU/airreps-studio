/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082376f0 — S605 CM4 image, flash 0x082376F0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082376f0__082376f0.c.
 *
 * Original disassembly:
 *   cbz r0, .L8237700_082376f0
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   movw.w r0, #0x307
 *   b.w ext_081d942c
 *   .L8237700_082376f0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d942c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082376f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return a0;
    return ext_081d942c(0x307, 0, 0, 0);
}
