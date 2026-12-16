/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0824592c — S705 CM4 image, flash 0x0824592C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824592c__0824592c.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   mov r0, r1
 *   b.w ext_08245564
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08245564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824592c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0;
    uint32_t r0 = r1;
    return ext_08245564(r0, r1, a2, a3);
}
