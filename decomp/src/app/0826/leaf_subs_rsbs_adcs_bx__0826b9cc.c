/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_subs_rsbs_adcs_bx__0826b9cc — S865 CM4 image, flash 0x0826B9CC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0826b9cc__0826b9cc.c.
 *
 * Original disassembly:
 *   subs r3, r1, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_rsbs_adcs_bx__0826b9cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 - a0;
    uint32_t r0 = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u; /* C out of rsbs: no borrow */

    r0 = r0 + r3 + carry;
    return r0;
}
