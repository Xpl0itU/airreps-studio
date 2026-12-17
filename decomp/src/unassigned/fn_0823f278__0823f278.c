/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823f278 — S605 CM4 image, flash 0x0823F278, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823f278__0823f278.c.
 *
 * Original disassembly:
 *   cbz r0, .L823f284_0823f278
 *   cmp r0, #1
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #4
 *   bx lr
 *   .L823f284_0823f278:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823f278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 3;
    }
    if (a0 != 1) {
        return 0xff;
    }
    return 4;
}
