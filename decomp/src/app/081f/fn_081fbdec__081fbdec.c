/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 35 seeded input cases (93 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fbdec — S605 CM4 image, flash 0x081FBDEC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbdec__081fbdec.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   mov r4, r3
 *   .L81fbdf2_081fbdec:
 *   sxtb r2, r3
 *   cmp r1, r2
 *   bgt .L81fbdfa_081fbdec
 *   pop {r4, pc}
 *   .L81fbdfa_081fbdec:
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fbdf2_081fbdec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbdec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4 = 0;
    int32_t r2;

L81fbdf2_081fbdec:
    r2 = (int32_t)(int8_t)(uint8_t)r3;
    if ((int32_t)a1 <= r2) return a0;
L81fbdfa_081fbdec:
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L81fbdf2_081fbdec;
}
