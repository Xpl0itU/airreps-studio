/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cmp_b_subs_cmp__081ecc76 — S865 CM4 image, flash 0x081ECC76, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081ecc76__081ecc76.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81ecc8c_081ecc76
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81ecc90_081ecc76
 *   subs r0, #0xa
 *   cmp r0, #5
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #6
 *   bx lr
 *   .L81ecc8c_081ecc76:
 *   movs r0, #1
 *   bx lr
 *   .L81ecc90_081ecc76:
 *   movs r0, #5
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_b_subs_cmp__081ecc76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (r0 <= 3) {
        goto L81ecc8c_081ecc76;
    }
    r3 = r0 - 4;
    if (r3 <= 1) {
        goto L81ecc90_081ecc76;
    }
    r0 = r0 - 0xa;
    if (r0 > 5) {
        r0 = 0;
    } else {
        r0 = 6;
    }
    return r0;

L81ecc8c_081ecc76:
    return 1;

L81ecc90_081ecc76:
    return 5;
}
