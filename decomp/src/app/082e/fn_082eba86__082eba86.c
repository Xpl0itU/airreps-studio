/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 60 seeded input cases (68 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082eba86 — S605 CM4 image, flash 0x082EBA86, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082eba86__082eba86.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r0
 *   movs r0, #0
 *   mov r3, r0
 *   .L82eba8e_082eba86:
 *   cmp r3, r2
 *   blt .L82eba94_082eba86
 *   pop {r4, r5, r6, pc}
 *   .L82eba94_082eba86:
 *   ldrh.w r6, [r4, r3, lsl #1]
 *   ldrh.w r5, [r1, r3, lsl #1]
 *   adds r3, #1
 *   smlabb.w r0, r6, r5, r0
 *   b .L82eba8e_082eba86
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082eba86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0;
    uint32_t r4 = a0;
    uint32_t r5;
    uint32_t r6;
    uint32_t r3 = 0;
    (void)a3;
L82eba8e_082eba86:
    if ((int32_t)r3 >= (int32_t)a2)
        return r0;
L82eba94_082eba86:
    r6 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + r3 * 2u);
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + r3 * 2u);
    r3 += 1u;
    r0 = (uint32_t)((int32_t)(int16_t)r6 * (int32_t)(int16_t)r5 + (int32_t)r0);
    goto L82eba8e_082eba86;
}
