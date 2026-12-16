/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08241bb0 — S705 CM4 image, flash 0x08241BB0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08241bb0__08241bb0.c.
 *
 * Original disassembly:
 *   cbnz r0, .L8241bb6_08241bb0
 *   b.w ext_082418a0
 *   .L8241bb6_08241bb0:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082418a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241bb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return 1;
    }
    return ext_082418a0(a0, a1, a2, a3);
}
