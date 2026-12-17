/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 58 seeded input cases (70 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 58 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe0e8 — S605 CM4 image, flash 0x081FE0E8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe0e8__081fe0e8.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r5, [pc, #0x1c]
 *   mov r4, r0
 *   movs r0, #3
 *   ldr r6, [r5, #0x14]
 *   bl ext_081fe098
 *   ldrb r3, [r5, #0x10]
 *   cbz r3, .L81fe104_081fe0e8
 *   mov r0, r4
 *   mov r3, r6
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 *   .L81fe104_081fe0e8:
 *   pop {r4, r5, r6, pc}
 *   .word 0x14232120  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe0e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;

    r5 = 0x14232120u;
    r4 = r0;
    r0 = 3;
    r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0x14);
    r0 = ext_081fe098(r0, r1, r2, r3);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x10);
    if (r3 == 0) goto L81fe104_081fe0e8;
    r0 = r4;
    r3 = r6;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L81fe104_081fe0e8:
    return r0;
}
