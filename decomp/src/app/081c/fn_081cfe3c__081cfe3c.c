/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cfe3c — S705 CM4 image, flash 0x081CFE3C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cfe3c__081cfe3c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   cbnz r0, .L81cfe52_081cfe3c
 *   ldr r3, [r3, #0x18]
 *   .L81cfe42_081cfe3c:
 *   lsls r2, r3, #0x1e
 *   bmi .L81cfe56_081cfe3c
 *   tst.w r3, #1
 *   ite eq
 *   moveq r0, #2
 *   movne r0, #1
 *   bx lr
 *   .L81cfe52_081cfe3c:
 *   ldr r3, [r3, #0x48]
 *   b .L81cfe42_081cfe3c
 *   .L81cfe56_081cfe3c:
 *   movs r0, #0
 *   bx lr
 *   .word 0xa2090000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfe3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2090000u;
    uint32_t r2;
    if (a0 != 0) {
        goto L81cfe52_081cfe3c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
L81cfe42_081cfe3c:
    r2 = r3 << 30;
    if ((r2 & 0x80000000u) != 0) {
        goto L81cfe56_081cfe3c;
    }
    if ((r3 & 1u) == 0) {
        return 2;
    }
    return 1;
L81cfe52_081cfe3c:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x48);
    goto L81cfe42_081cfe3c;
L81cfe56_081cfe3c:
    return 0;
}
