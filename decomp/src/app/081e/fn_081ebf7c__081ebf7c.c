/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ebf7c — S605 CM4 image, flash 0x081EBF7C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ebf7c__081ebf7c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   uxtb r0, r0
 *   bl ext_081ebef0
 *   cbz r0, .L81ebf96_081ebf7c
 *   ldr r0, [r0, #0x20]
 *   .L81ebf8a_081ebf7c:
 *   cbz r0, .L81ebf96_081ebf7c
 *   ldr r3, [r0, #8]
 *   cmp r3, r1
 *   beq .L81ebf96_081ebf7c
 *   ldr r0, [r0]
 *   b .L81ebf8a_081ebf7c
 *   .L81ebf96_081ebf7c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebef0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebf7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1 = a0;
    uint32_t r3;

    r0 = ext_081ebef0(a0 & 0xffu, r1, a2, a3);
    if (r0 == 0) {
        goto L81ebf96_081ebf7c;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
L81ebf8a_081ebf7c:
    if (r0 == 0) {
        goto L81ebf96_081ebf7c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    if (r3 == r1) {
        goto L81ebf96_081ebf7c;
    }
    r0 = *(uint32_t *)(uintptr_t)r0;
    goto L81ebf8a_081ebf7c;
L81ebf96_081ebf7c:
    return r0;
}
