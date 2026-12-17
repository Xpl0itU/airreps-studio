/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 37 seeded input cases (91 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fbe74 — S605 CM4 image, flash 0x081FBE74, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbe74__081fbe74.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   .L81fbe78_081fbe74:
 *   sxtb r4, r3
 *   cmp r2, r4
 *   bgt .L81fbe80_081fbe74
 *   pop {r4, pc}
 *   .L81fbe80_081fbe74:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fbe78_081fbe74
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbe74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L81fbe78_081fbe74:
    r4 = (uint32_t)(int32_t)(int8_t)(uint8_t)r3;
    if ((int32_t)a2 <= (int32_t)r4) return a0;
L81fbe80_081fbe74:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L81fbe78_081fbe74;
}
