/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_strb_cbz_lsrs__08251a5c — S865 CM4 image, flash 0x08251A5C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08251a5c__08251a5c.c.
 *
 * Original disassembly:
 *   cbz r0, .L8251a60_08251a5c
 *   strb r2, [r0]
 *   .L8251a60_08251a5c:
 *   cbz r1, .L8251a66_08251a5c
 *   lsrs r2, r2, #8
 *   strb r2, [r1]
 *   .L8251a66_08251a5c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_strb_cbz_lsrs__08251a5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;

    if (a0 == 0) {
        goto L8251a60_08251a5c;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint8_t)r2;

L8251a60_08251a5c:
    if (a1 == 0) {
        goto L8251a66_08251a5c;
    }
    r2 = r2 >> 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)r2;

L8251a66_08251a5c:
    return a0;
}
