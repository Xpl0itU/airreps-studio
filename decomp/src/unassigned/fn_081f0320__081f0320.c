/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081f0320 — S705 CM4 image, flash 0x081F0320, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f0320__081f0320.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f0326_081f0320
 *   b.w ext_081f0132
 *   .L81f0326_081f0320:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0132(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    return ext_081f0132(a0, a1, a2, a3);
}
