/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081ed02c — S705 CM4 image, flash 0x081ED02C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ed02c__081ed02c.c.
 *
 * Original disassembly:
 *   subs r3, r1, r0
 *   cmp r1, r0
 *   it lo
 *   addlo.w r3, r3, #0x7d00000
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ed02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 - a0;
    if (a1 < a0) {
        r3 = r3 + 0x7d00000u;
    }
    return r3;
}
