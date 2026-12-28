/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldrh_ldrh_tst_ite__08274edc — S865 CM4 image, flash 0x08274EDC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08274edc__08274edc.c.
 *
 * Original disassembly:
 *   ldrh r2, [r0, #0x14]
 *   ldrh r3, [r1]
 *   tst r2, r3
 *   ite ne
 *   movne r0, #1
 *   moveq r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrh_ldrh_tst_ite__08274edc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r0;

    if ((r2 & r3) != 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
