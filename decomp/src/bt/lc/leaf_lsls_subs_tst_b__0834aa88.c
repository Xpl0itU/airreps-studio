/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 117 seeded input cases (11 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_lsls_subs_tst_b__0834aa88 — S865 CM4 image, flash 0x0834AA88, 20 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0834aa88__0834aa88.c.
 *
 * Original disassembly:
 *   lsls r3, r1, #1
 *   subs r2, r2, r0
 *   .L834aa8c_0834aa88:
 *   tst.w r2, #0x8000000
 *   bne .L834aa96_0834aa88
 *   subs r2, r2, r3
 *   cbnz r1, .L834aa98_0834aa88
 *   .L834aa96_0834aa88:
 *   bx lr
 *   .L834aa98_0834aa88:
 *   add r0, r3
 *   b .L834aa8c_0834aa88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_lsls_subs_tst_b__0834aa88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 << 1;
    uint32_t r2 = a2 - a0;
    uint32_t r0 = a0;

L834aa8c_0834aa88:
    if ((r2 & 0x08000000u) != 0) {
        goto L834aa96_0834aa88;
    }
    r2 = r2 - r3;
    if (a1 != 0) {
        goto L834aa98_0834aa88;
    }

L834aa96_0834aa88:
    return r0;

L834aa98_0834aa88:
    r0 = r0 + r3;
    goto L834aa8c_0834aa88;
}
