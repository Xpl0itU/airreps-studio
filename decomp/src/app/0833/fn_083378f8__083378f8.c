/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_083378f8 — S705 CM4 image, flash 0x083378F8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083378f8__083378f8.c.
 *
 * Original disassembly:
 *   cbz r0, .L83378fe_083378f8
 *   b.w ext_08336b76
 *   .L83378fe_083378f8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08336b76(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083378f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return ext_08336b76(a0, a1, a2, a3);
    }
    return a0;
}
