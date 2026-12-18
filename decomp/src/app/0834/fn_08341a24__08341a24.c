/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08341a24 — S605 CM4 image, flash 0x08341A24, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08341a24__08341a24.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0xa
 *   .L8341a28_08341a24:
 *   cmp r0, #9
 *   bhi .L8341a36_08341a24
 *   cbz r0, .L8341a30_08341a24
 *   adds r3, #1
 *   .L8341a30_08341a24:
 *   add.w r0, r3, #0x1d
 *   bx lr
 *   .L8341a36_08341a24:
 *   adds r3, #1
 *   udiv.w r0, r0, r2
 *   b .L8341a28_08341a24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08341a24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0xa;
    uint32_t r3 = 0;

L8341a28_08341a24:
    if (r0 > 9) {
        goto L8341a36_08341a24;
    }
    if (r0 != 0) {
        r3 += 1;
    }
L8341a30_08341a24:
    r0 = r3 + 0x1d;
    return r0;
L8341a36_08341a24:
    r3 += 1;
    r0 = r0 / r2;
    goto L8341a28_08341a24;
}
