/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081df5d8 — S705 CM4 image, flash 0x081DF5D8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081df5d8__081df5d8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   add.w r0, r3, r0, lsl #4
 *   movs r3, #0
 *   .L81df5e0_081df5d8:
 *   cmp r3, #4
 *   bne .L81df5e8_081df5d8
 *   movs r0, #0
 *   bx lr
 *   .L81df5e8_081df5d8:
 *   ldr.w r2, [r0], #4
 *   cbnz r2, .L81df5f2_081df5d8
 *   adds r3, #1
 *   b .L81df5e0_081df5d8
 *   .L81df5f2_081df5d8:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420ac94  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081df5d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1420ac94u + (a0 << 4);
    uint32_t r3 = 0;
    uint32_t r2;
L81df5e0_081df5d8:
    if (r3 == 4)
        return 0;
    goto L81df5e8_081df5d8;
L81df5e8_081df5d8:
    r2 = *(uint32_t *)(uintptr_t)r0;
    r0 += 4;
    if (r2 != 0)
        goto L81df5f2_081df5d8;
    r3 += 1;
    goto L81df5e0_081df5d8;
L81df5f2_081df5d8:
    return 1;
}
