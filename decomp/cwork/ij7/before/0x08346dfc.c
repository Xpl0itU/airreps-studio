/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_ldrh_bx_movw__08346dfc — S865 CM4 image, flash 0x08346DFC, 14 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08346dfc__08346dfc.c.
 *
 * Original disassembly:
 *   cbz r0, .L8346e04_08346dfc
 *   ldrh.w r0, [r0, #-0x4]
 *   bx lr
 *   .L8346e04_08346dfc:
 *   movw.w r0, #0xffff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrh_bx_movw__08346dfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8346e04_08346dfc;
    }
    return *(uint16_t *)((uint8_t *)(uintptr_t)a0 - 4);

L8346e04_08346dfc:
    return 0xffff;
}
