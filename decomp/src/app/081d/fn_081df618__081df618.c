/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081df618 — S605 CM4 image, flash 0x081DF618, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081df618__081df618.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   add.w r0, r3, r0, lsl #4
 *   movs r3, #0
 *   .L81df620_081df618:
 *   cmp r3, #4
 *   bne .L81df628_081df618
 *   movs r0, #0
 *   bx lr
 *   .L81df628_081df618:
 *   ldr.w r2, [r0], #4
 *   cbnz r2, .L81df632_081df618
 *   adds r3, #1
 *   b .L81df620_081df618
 *   .L81df632_081df618:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420a758  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081df618(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420a758u;
    uint32_t r0 = r3 + (a0 << 4);
    uint32_t r2;

    r3 = 0;
L81df620_081df618:
    if (r3 == 4u) {
        r0 = 0;
        return r0;
    }
    r2 = *(uint32_t *)(uintptr_t)r0;
    r0 += 4;
    if (r2 != 0) {
        r0 = 1;
        return r0;
    }
    r3 += 1;
    goto L81df620_081df618;
}
