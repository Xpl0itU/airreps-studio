/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fddc0 — S605 CM4 image, flash 0x081FDDC0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fddc0__081fddc0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081ce4f4
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce4f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fddc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081ce4f4(a0, a1, a2, a3);
    uint32_t r3 = r0 - 1;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = (0u - r3) + r3 + carry;
    return r0;
}
