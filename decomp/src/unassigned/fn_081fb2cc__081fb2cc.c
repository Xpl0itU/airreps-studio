/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 34 seeded input cases (94 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fb2cc — S705 CM4 image, flash 0x081FB2CC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fb2cc__081fb2cc.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   mov r4, r3
 *   .L81fb2d2_081fb2cc:
 *   sxtb r2, r3
 *   cmp r1, r2
 *   bgt .L81fb2da_081fb2cc
 *   pop {r4, pc}
 *   .L81fb2da_081fb2cc:
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb2d2_081fb2cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4 = r3;

L81fb2d2_081fb2cc:
    {
        int32_t r2 = (int32_t)(int8_t)(r3 & 0xff);
        if ((int32_t)a1 > r2) {
            goto L81fb2da_081fb2cc;
        }
        return a0;
    }
L81fb2da_081fb2cc:
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 += 1;
    goto L81fb2d2_081fb2cc;
}
