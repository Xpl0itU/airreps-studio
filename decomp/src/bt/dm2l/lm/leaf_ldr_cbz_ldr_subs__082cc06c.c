/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldr_cbz_ldr_subs__082cc06c — S865 CM4 image, flash 0x082CC06C, 22 bytes.
 * Module: bt/dm2l/lm [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082cc06c__082cc06c.c.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   cbz r3, .L82cc07e_082cc06c
 *   ldr r3, [r3, #4]
 *   subs r0, #7
 *   lsr.w r0, r3, r0
 *   and.w r0, r0, #1
 *   bx lr
 *   .L82cc07e_082cc06c:
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldr_subs__082cc06c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r0;

    if (r3 == 0) {
        goto L82cc07e_082cc06c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r0 = a0 - 7;
    r0 = r3 >> (r0 & 0xff); /* lsr.w r0, r3, r0 */
    r0 = r0 & 1u;
    return r0;

L82cc07e_082cc06c:
    r0 = r3;
    return r0;
}
