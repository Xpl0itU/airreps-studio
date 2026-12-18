/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_ldrb_bx_mov__0821338c — S865 CM4 image, flash 0x0821338C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0821338c__0821338c.c.
 *
 * Original disassembly:
 *   cbz r0, .L8213392_0821338c
 *   ldrb r0, [r0, #0xe]
 *   bx lr
 *   .L8213392_0821338c:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrb_bx_mov__0821338c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8213392_0821338c;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);

L8213392_0821338c:
    return 0xffffffffu;
}
