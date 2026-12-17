/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f1798 — S605 CM4 image, flash 0x081F1798, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f1798__081f1798.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbnz r3, .L81f17a4_081f1798
 *   .L81f17a0_081f1798:
 *   movs r0, #3
 *   .L81f17a2_081f1798:
 *   pop {r4, pc}
 *   .L81f17a4_081f1798:
 *   bl ext_081f0172
 *   cmp r0, #0
 *   beq .L81f17a0_081f1798
 *   ldr r3, [r4]
 *   ldrb r0, [r3, #1]
 *   b .L81f17a2_081f1798
 *   .word 0x14230ca0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0172(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f1798(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14230ca0;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    uint32_t r0;
    if (r3 == 0) {
L81f17a0_081f1798:
        r0 = 3;
        goto L81f17a2_081f1798;
    }
    r0 = ext_081f0172(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L81f17a0_081f1798;
    }
    r3 = *(uint32_t *)(uintptr_t)r4;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
L81f17a2_081f1798:
    return r0;
}
