/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e62c4 — S605 CM4 image, flash 0x081E62C4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e62c4__081e62c4.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r3, lr}
 *   mov r0, r1
 *   bl ext_081e58dc
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e58dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e62c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r3;
    uint32_t carry;
    r1 = 0u;
    r0 = r1;
    r0 = ext_081e58dc(r0, r1, a2, a3);
    r3 = r0 - 1u;
    r0 = 0u - r3;
    carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}
