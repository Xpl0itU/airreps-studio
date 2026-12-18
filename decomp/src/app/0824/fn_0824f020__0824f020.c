/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0824f020 — S705 CM4 image, flash 0x0824F020, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824f020__0824f020.c.
 *
 * Original disassembly:
 *   cbz r1, .L824f024_0824f020
 *   strb r0, [r1]
 *   .L824f024_0824f020:
 *   cbz r2, .L824f02a_0824f020
 *   lsrs r0, r0, #0x10
 *   strb r0, [r2]
 *   .L824f02a_0824f020:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824f020(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 != 0) {
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)a0;
    }
    if (a2 != 0) {
        a0 >>= 0x10;
        *(uint8_t *)(uintptr_t)a2 = (uint8_t)a0;
    }
    return a0;
}
