/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_strb_cbz_lsrs__08252500 — S865 CM4 image, flash 0x08252500, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08252500__08252500.c.
 *
 * Original disassembly:
 *   cbz r1, .L8252504_08252500
 *   strb r0, [r1]
 *   .L8252504_08252500:
 *   cbz r2, .L825250a_08252500
 *   lsrs r0, r0, #0x10
 *   strb r0, [r2]
 *   .L825250a_08252500:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_strb_cbz_lsrs__08252500(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (a1 == 0) {
        goto L8252504_08252500;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)r0;

L8252504_08252500:
    if (a2 == 0) {
        goto L825250a_08252500;
    }
    r0 = r0 >> 0x10;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0) = (uint8_t)r0;

L825250a_08252500:
    return r0;
}
