/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 117 seeded input cases (11 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_lsls_subs_tst_b — S865 CM4 image, flash 0x0834AA88, 20 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 *   .L834aa8c:
 *   tst.w r2, #0x8000000
 *   bne .L834aa96
 *   subs r2, r2, r3
 *   cbnz r1, .L834aa98
 *   .L834aa96:
 *   bx lr
 *   .L834aa98:
 *   add r0, r3
 *   b .L834aa8c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_lsls_subs_tst_b(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - a0;
    uint32_t r0 = a0;

L834aa8c:
    if ((r2 & 0x08000000u) != 0) {
        goto L834aa96;
    }
    r2 = r2 - r3;
    if (a1 != 0) {
        goto L834aa98;
    }

L834aa96:
    return r0;

L834aa98:
    r0 = r0 + r3;
    goto L834aa8c;
}
