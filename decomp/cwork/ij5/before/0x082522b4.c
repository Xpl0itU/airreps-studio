/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_adds_bic_add__082522b4 — S865 CM4 image, flash 0x082522B4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082522b4__082522b4.c.
 *
 * Original disassembly:
 *   cbz r0, .L82522be_082522b4
 *   adds r1, #3
 *   bic.w r1, r1, #3
 *   add r0, r1
 *   .L82522be_082522b4:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_adds_bic_add__082522b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;

    if (a0 != 0) {
        r1 = r1 + 3;
        r1 = r1 & ~3u;
        a0 = a0 + r1;
    }
    return a0;
}
