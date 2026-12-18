/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 29 seeded input cases (99 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fb354 — S705 CM4 image, flash 0x081FB354, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fb354__081fb354.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   .L81fb358_081fb354:
 *   sxtb r4, r3
 *   cmp r2, r4
 *   bgt .L81fb360_081fb354
 *   pop {r4, pc}
 *   .L81fb360_081fb354:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb358_081fb354
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb354(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;

L81fb358_081fb354:
    {
        int32_t r4 = (int32_t)(int8_t)(r3 & 0xff);
        if ((int32_t)a2 > r4) {
            goto L81fb360_081fb354;
        }
        return a0;
    }
L81fb360_081fb354:
    {
        uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
        r3 += 1;
        goto L81fb358_081fb354;
    }
}
