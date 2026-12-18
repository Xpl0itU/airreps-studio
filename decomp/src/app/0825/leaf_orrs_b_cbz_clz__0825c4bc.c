/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical; directed re-run: 16 directed a0==a1==0 cases: registers + non-stack memory writes identical
 * Proof tools: decomp/cwork/tools/verify_cx_directed.py (+ ae2_probe.py/verify_band.py machinery); record: decomp/cwork/adjudication-cx-0825c4bc.json.
 * leaf_orrs_b_cbz_clz__0825c4bc — S865 CM4 image, flash 0x0825C4BC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1), held by Task CV on coverage alone (return-3 block 0x0825c4d0 unexercised), and proof-gated by the Task CX directed re-run; candidate source: decomp/cwork/residue/fn_0825c4bc__0825c4bc.c.
 *
 * Original disassembly:
 *   orrs.w r3, r0, r1
 *   beq .L825c4d0_0825c4bc
 *   cbz r0, .L825c4cc_0825c4bc
 *   clz.w r0, r1
 *   lsrs r0, r0, #5
 *   bx lr
 *   .L825c4cc_0825c4bc:
 *   movs r0, #2
 *   bx lr
 *   .L825c4d0_0825c4bc:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_orrs_b_cbz_clz__0825c4bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if ((a0 | a1) == 0) {
        goto L825c4d0_0825c4bc;
    }
    if (a0 == 0) {
        goto L825c4cc_0825c4bc;
    }
    r0 = (uint32_t)__builtin_clz(a1);
    r0 = r0 >> 5;
    return r0;
L825c4cc_0825c4bc:
    r0 = 2;
    return r0;
L825c4d0_0825c4bc:
    r0 = 3;
    return r0;
}
