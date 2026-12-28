/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * app_fn_0820c1e6 — S865 CM4 image, flash 0x0820C1E6, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0820c1e6__0820c1e6.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   mov r3, r0
 *   cbz r0, .L820c1f6_0820c1e6
 *   cbz r1, .L820c1f6_0820c1e6
 *   cbz r2, .L820c1f6_0820c1e6
 *   pop {r4, r5}
 *   b.w ext_08309de0
 *   .L820c1f6_0820c1e6:
 *   mov r0, r3
 *   pop {r4, r5}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820c1e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;

    if (a0 == 0) {
        goto L820c1f6_0820c1e6;
    }
    if (a1 == 0) {
        goto L820c1f6_0820c1e6;
    }
    if (a2 == 0) {
        goto L820c1f6_0820c1e6;
    }
    /* r0–r3 at the tail branch: r0 = a0, r1 = a1, r2 = a2, r3 = a0 */
    return ext_08309de0(a0, a1, a2, r3);
L820c1f6_0820c1e6:
    return r3;
}
