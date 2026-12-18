/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldr_cbz_ldr_bic__082798b4 — S865 CM4 image, flash 0x082798B4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082798b4__082798b4.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   cbz r0, .L82798c4_082798b4
 *   ldr r3, [r0, #4]
 *   bic.w r3, r3, #0xff0000
 *   subs r3, r1, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L82798c4_082798b4:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldr_bic__082798b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r3;
    uint32_t c;

    if (r0 == 0) {
        goto L82798c4_082798b4;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r3 = r3 & ~0xff0000u;
    r3 = a1 - r3;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;

L82798c4_082798b4:
    return r0;
}
