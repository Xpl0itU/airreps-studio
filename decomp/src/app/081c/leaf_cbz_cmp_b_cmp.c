/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_cmp_b_cmp — S865 CM4 image, flash 0x081CD37E, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   cbz r0, .L81cd398
 *   cmp r0, #3
 *   beq .L81cd392
 *   cmp r0, #1
 *   beq .L81cd396
 *   cmp r0, #7
 *   ite eq
 *   moveq r0, #3
 *   movne r0, #0xff
 *   bx lr
 *   .L81cd392:
 *   movs r0, #1
 *   bx lr
 *   .L81cd396:
 *   movs r0, #2
 *   .L81cd398:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_cmp_b_cmp(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (r0 == 0) {
        goto L81cd398;
    }
    if (r0 == 3) {
        goto L81cd392;
    }
    if (r0 == 1) {
        goto L81cd396;
    }
    if (r0 == 7) {
        r0 = 3;
    } else {
        r0 = 0xff;
    }
    return r0;

L81cd392:
    r0 = 1;
    return r0;

L81cd396:
    r0 = 2;

L81cd398:
    return r0;
}
