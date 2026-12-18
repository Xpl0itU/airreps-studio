/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_0820c1fc — S865 CM4 image, flash 0x0820C1FC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0820c1fc__0820c1fc.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r3, r0
 *   cbz r0, .L820c20c_0820c1fc
 *   cbz r2, .L820c20c_0820c1fc
 *   ldr.w r4, [sp], #4
 *   b.w ext_082665c0
 *   .L820c20c_0820c1fc:
 *   mov r0, r3
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820c1fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;

    if (a0 == 0) {
        goto L820c20c_0820c1fc;
    }
    if (a2 == 0) {
        goto L820c20c_0820c1fc;
    }
    /* ldr.w r4, [sp], #4 restores r4 */
    return ext_082665c0(a0, a1, a2, a3);

L820c20c_0820c1fc:
    /* ldr.w r4, [sp], #4 restores r4 */
    return r3;
}
