/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d0eb8 — S705 CM4 image, flash 0x081D0EB8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d0eb8__081d0eb8.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bne .L81d0ec0_081d0eb8
 *   b.w ext_081d0c84
 *   .L81d0ec0_081d0eb8:
 *   b.w ext_081d0d3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0c84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0d3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0eb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        return ext_081d0c84(a0, a1, a2, a3);
    }
    return ext_081d0d3c(a0, a1, a2, a3);
}
