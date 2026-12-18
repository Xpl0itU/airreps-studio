/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_081fc7fc — S865 CM4 image, flash 0x081FC7FC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081fc7fc__081fc7fc.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r4, r0
 *   mov r0, r1
 *   mov r1, r2
 *   mov r2, r3
 *   cbnz r4, .L81fc810_081fc7fc
 *   ldr.w r4, [sp], #4
 *   b.w ext_08267e20
 *   .L81fc810_081fc7fc:
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_081fc7fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a1;
    uint32_t r1 = a2;
    uint32_t r2 = a3;

    if (r4 != 0) {
        goto L81fc810_081fc7fc;
    }
    /* ldr.w r4, [sp], #4 restores r4 */
    return ext_08267e20(r0, r1, r2, a3);

L81fc810_081fc7fc:
    /* ldr.w r4, [sp], #4 restores r4 */
    return r0;
}
