/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_movs_movs_cmp_b — S865 CM4 image, flash 0x08345CA0, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0xa
 *   .L8345ca4:
 *   cmp r0, #9
 *   bhi .L8345cb2
 *   cbz r0, .L8345cac
 *   adds r3, #1
 *   .L8345cac:
 *   add.w r0, r3, #0x1d
 *   bx lr
 *   .L8345cb2:
 *   adds r3, #1
 *   udiv.w r0, r0, r2
 *   b .L8345ca4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_movs_movs_cmp_b(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0xa;
    uint32_t r0 = a0;

L8345ca4:
    if (r0 > 9) {
        goto L8345cb2;
    }
    if (r0 != 0) {
        r3 = r3 + 1;
    }

L8345cac:
    return r3 + 0x1d;

L8345cb2:
    r3 = r3 + 1;
    r0 = r0 / r2; /* udiv.w r0, r0, r2 */
    goto L8345ca4;
}
