/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ed09c — S605 CM4 image, flash 0x081ED09C, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ed09c__081ed09c.c.
 *
 * Original disassembly:
 *   cbz r0, .L81ed0a0_081ed09c
 *   adds r0, #0xc
 *   .L81ed0a0_081ed09c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ed09c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return a0 + 0xc;
    }
    return a0;
}
