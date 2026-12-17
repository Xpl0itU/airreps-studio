/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ebef0 — S605 CM4 image, flash 0x081EBEF0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ebef0__081ebef0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   .L81ebef2_081ebef0:
 *   ldr r3, [r3]
 *   cbnz r3, .L81ebefa_081ebef0
 *   mov r0, r3
 *   bx lr
 *   .L81ebefa_081ebef0:
 *   ldrb r2, [r3, #4]
 *   cmp r2, r0
 *   bne .L81ebef2_081ebef0
 *   adds r0, r3, #4
 *   bx lr
 *   .word 0x14230c6c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ebef0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2;
    uint32_t r3 = a3;
    r3 = 0x14230c6cu;
L81ebef2_081ebef0:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    if (r3 != 0) {
        goto L81ebefa_081ebef0;
    }
    r0 = r3;
    return r0;
L81ebefa_081ebef0:
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    if (r2 != r0) {
        goto L81ebef2_081ebef0;
    }
    r0 = r3 + 4;
    return r0;
}
