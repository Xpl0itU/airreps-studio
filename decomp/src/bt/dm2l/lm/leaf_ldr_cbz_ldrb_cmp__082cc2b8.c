/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_cbz_ldrb_cmp__082cc2b8 — S865 CM4 image, flash 0x082CC2B8, 14 bytes.
 * Module: bt/dm2l/lm [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082cc2b8__082cc2b8.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L82cc2c4_082cc2b8
 *   ldrb r3, [r3]
 *   cmp r3, r2
 *   it eq
 *   strbeq r1, [r0, #4]
 *   .L82cc2c4_082cc2b8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldrb_cmp__082cc2b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

    if (r3 == 0) {
        goto L82cc2c4_082cc2b8;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0);
    if (r3 == a2) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)a1;
    }

L82cc2c4_082cc2b8:
    return a0;
}
