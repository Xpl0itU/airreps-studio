/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_cmp_b_subs_cmp__081e934c — S865 CM4 image, flash 0x081E934C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081e934c__081e934c.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81e9362_081e934c
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81e9366_081e934c
 *   subs r0, #6
 *   cmp r0, #4
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #2
 *   bx lr
 *   .L81e9362_081e934c:
 *   movs r0, #0
 *   bx lr
 *   .L81e9366_081e934c:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_b_subs_cmp__081e934c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 <= 3) {
        goto L81e9362_081e934c;
    }
    r3 = a0 - 4;
    if (r3 <= 1) {
        goto L81e9366_081e934c;
    }
    a0 = a0 - 6;
    if (a0 > 4) {
        a0 = 0;
    } else {
        a0 = 2;
    }
    return a0;
L81e9362_081e934c:
    return 0;
L81e9366_081e934c:
    return 1;
}
