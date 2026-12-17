/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0833ba94 — S605 CM4 image, flash 0x0833BA94, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833ba94__0833ba94.c.
 *
 * Original disassembly:
 *   cbz r0, .L833ba9a_0833ba94
 *   b.w ext_0833ad12
 *   .L833ba9a_0833ba94:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ad12(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833ba94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0) {
        goto L833ba9a_0833ba94;
    }
    return ext_0833ad12(r0, a1, a2, a3);
L833ba9a_0833ba94:
    return r0;
}
