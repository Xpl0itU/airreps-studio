/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 50 seeded input cases (78 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe160 — S605 CM4 image, flash 0x081FE160, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe160__081fe160.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r0, #0xe
 *   ldr r5, [r4, #0x6c]
 *   bl ext_081fe098
 *   ldrb.w r0, [r4, #0x68]
 *   cbz r0, .L81fe17a_081fe160
 *   mov r3, r5
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 *   .L81fe17a_081fe160:
 *   pop {r4, r5, r6, pc}
 *   .word 0x14232120  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    uint32_t r5;

    r4 = 0x14232120u;
    r0 = 0xe;
    r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x6c);
    r0 = ext_081fe098(r0, r1, r2, r3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x68);
    if (r0 == 0) goto L81fe17a_081fe160;
    r3 = r5;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L81fe17a_081fe160:
    return r0;
}
