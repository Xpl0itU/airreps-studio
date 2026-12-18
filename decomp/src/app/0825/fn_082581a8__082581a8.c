/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082581a8 — S705 CM4 image, flash 0x082581A8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082581a8__082581a8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825b408
 *   subs r3, r0, #2
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082581a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_0825b408(r0, r1, r2, r3);
    r3 = r0 - 2;
    {
        uint32_t carry = (r3 == 0) ? 1u : 0u;
        r0 = 0u - r3;
        r0 = r0 + r3 + carry;
    }
    return r0;
}
