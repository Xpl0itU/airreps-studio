/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356618 — S705 CM4 image, flash 0x08356618, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356618__08356618.c.
 *
 * Original disassembly:
 *   push {r1, r2, r3}
 *   push {r0, r1, lr}
 *   add r3, sp, #0xc
 *   mov r1, r0
 *   ldr.w r2, [r3], #4
 *   str r3, [sp, #4]
 *   movs r0, #1
 *   bl ext_0835650c
 *   add sp, #8
 *   ldr.w lr, [sp], #4
 *   add sp, #0xc
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835650c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356618(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[6];
    stack[0] = a0;
    stack[1] = a1;
    stack[2] = 0;
    stack[3] = a1;
    stack[4] = a2;
    stack[5] = a3;
    a3 = (uint32_t)(uintptr_t)&stack[3];
    a1 = a0;
    a2 = stack[3];
    a3 = a3 + 4;
    stack[1] = a3;
    a0 = 1;
    (void)ext_0835650c(a0, a1, a2, a3);
    return a0;
}
