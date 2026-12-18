/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldrb_cmp_ite_ldrb__08281a7a — S865 CM4 image, flash 0x08281A7A, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08281a7a__08281a7a.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0xe
 *   ite eq
 *   ldrbeq r0, [r0, #6]
 *   ldrbne r0, [r0, #3]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_cmp_ite_ldrb__08281a7a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0;

    if (r3 == 0xe) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    }
    return r0;
}
