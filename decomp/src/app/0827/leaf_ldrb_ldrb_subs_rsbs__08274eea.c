/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldrb_ldrb_subs_rsbs__08274eea — S865 CM4 image, flash 0x08274EEA, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08274eea__08274eea.c.
 *
 * Original disassembly:
 *   ldrb.w r0, [r0, #0x20]
 *   ldrb r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_ldrb_subs_rsbs__08274eea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t c;

    r3 = r0 - r3;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;
}
