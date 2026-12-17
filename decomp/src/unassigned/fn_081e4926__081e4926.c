/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e4926 — S605 CM4 image, flash 0x081E4926, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e4926__081e4926.c.
 *
 * Original disassembly:
 *   sub.w r3, r0, #9
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e4926(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 - 9;
    uint32_t r0 = 0u - r3;
    uint32_t c = (r3 == 0) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}
