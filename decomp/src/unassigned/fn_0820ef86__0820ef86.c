/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0820ef86 — S605 CM4 image, flash 0x0820EF86, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820ef86__0820ef86.c.
 *
 * Original disassembly:
 *   cbz r0, .L820ef8c_0820ef86
 *   b.w ext_08306148
 *   .L820ef8c_0820ef86:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ef86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_08306148(a0, a1, a2, a3);
}
