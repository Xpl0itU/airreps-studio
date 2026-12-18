/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_subs_tst_ite__08290f44 — S865 CM4 image, flash 0x08290F44, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08290f44__08290f44.c.
 *
 * Original disassembly:
 *   cbz r0, .L8290f50_08290f44
 *   subs r3, r0, #1
 *   tst r3, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L8290f50_08290f44:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_subs_tst_ite__08290f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (r0 == 0) {
        goto L8290f50_08290f44;
    }
    r3 = r0 - 1;
    if ((r3 & r0) == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }

L8290f50_08290f44:
    return r0;
}
