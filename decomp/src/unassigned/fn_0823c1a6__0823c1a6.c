/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0823c1a6 — S605 CM4 image, flash 0x0823C1A6, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823c1a6__0823c1a6.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   cbz r0, .L823c1b2_0823c1a6
 *   movs r2, #2
 *   movs r0, #1
 *   b.w ext_0823bf8c
 *   .L823c1b2_0823c1a6:
 *   movs r0, #0x14
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bf8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c1a6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1;
    uint32_t r2;

    r1 = r0;
    if (r0 == 0) {
        goto L823c1b2_0823c1a6;
    }
    r2 = 2;
    r0 = 1;
    return ext_0823bf8c(r0, r1, r2, a3);
L823c1b2_0823c1a6:
    return 0x14;
}
