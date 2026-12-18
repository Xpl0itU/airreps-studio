/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f84bc — S605 CM4 image, flash 0x081F84BC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f84bc__081f84bc.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   ldm r5!, {r0, r1, r2, r3}
 *   sub sp, #0x1c
 *   add r4, sp, #4
 *   stm r4!, {r0, r1, r2, r3}
 *   ldr r3, [r5]
 *   str r3, [r4]
 *   add r1, sp, #4
 *   movs r0, #8
 *   bl ext_081faf68
 *   add sp, #0x1c
 *   pop {r4, r5, pc}
 *   .word 0x083066f0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081faf68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f84bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x083066f0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r5;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 8);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0xc);
    r5 = r5 + 0x10;
    uint32_t stack[7];
    uint8_t *sp = (uint8_t *)stack;
    uint32_t r4 = (uint32_t)(uintptr_t)(sp + 4);
    *(uint32_t *)(uintptr_t)r4 = r0;
    r4 = r4 + 4;
    *(uint32_t *)(uintptr_t)r4 = r1;
    r4 = r4 + 4;
    *(uint32_t *)(uintptr_t)r4 = r2;
    r4 = r4 + 4;
    *(uint32_t *)(uintptr_t)r4 = r3;
    r4 = r4 + 4;
    r3 = *(uint32_t *)(uintptr_t)r5;
    *(uint32_t *)(uintptr_t)r4 = r3;
    r1 = (uint32_t)(uintptr_t)(sp + 4);
    r0 = 8;
    return ext_081faf68(r0, r1, r2, r3);
}
