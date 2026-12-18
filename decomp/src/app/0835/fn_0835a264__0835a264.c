/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835a264 — S605 CM4 image, flash 0x0835A264, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835a264__0835a264.c.
 *
 * Original disassembly:
 *   push {r1, r2, r3}
 *   push {r0, r1, lr}
 *   add r3, sp, #0xc
 *   mov r1, r0
 *   ldr.w r2, [r3], #4
 *   str r3, [sp, #4]
 *   movs r0, #1
 *   bl ext_0835a158
 *   add sp, #8
 *   ldr.w lr, [sp], #4
 *   add sp, #0xc
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835a158(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t stack[32];
    uint32_t sp = (uint32_t)(uintptr_t)stack + 24;
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;

    sp -= 12;
    *(uint32_t *)(uintptr_t)sp = r1;
    *(uint32_t *)(uintptr_t)(sp + 4) = r2;
    *(uint32_t *)(uintptr_t)(sp + 8) = r3;
    sp -= 12;
    *(uint32_t *)(uintptr_t)sp = r0;
    *(uint32_t *)(uintptr_t)(sp + 4) = r1;
    *(uint32_t *)(uintptr_t)(sp + 8) = 0;
    r3 = sp + 0xc;
    r1 = r0;
    r2 = *(uint32_t *)(uintptr_t)r3;
    r3 += 4;
    *(uint32_t *)(uintptr_t)(sp + 4) = r3;
    r0 = 1;
    r0 = ext_0835a158(r0, r1, r2, r3);
    sp += 8;
    sp += 4;
    sp += 0xc;
    return r0;
}
