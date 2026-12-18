/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082803b0 — S705 CM4 image, flash 0x082803B0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082803b0__082803b0.c.
 *
 * Original disassembly:
 *   adds r1, #0x24
 *   subs r3, r1, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082803b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1 + 0x24;
    uint32_t r3 = r1 - a0;
    uint32_t carry = (r3 == 0) ? 1u : 0u;
    uint32_t r0 = 0u - r3;
    r0 = r0 + r3 + carry;
    return r0;
}
