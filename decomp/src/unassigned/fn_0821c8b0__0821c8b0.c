/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821c8b0 — S605 CM4 image, flash 0x0821C8B0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821c8b0__0821c8b0.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   str r1, [sp, #4]
 *   ldrb r3, [r0, #0x1c]
 *   str r3, [sp]
 *   ldr r3, [r0, #0x18]
 *   mov r4, r0
 *   mov r5, r1
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   movs r2, #3
 *   bl ext_08305298
 *   strb r5, [r4, #0x1c]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x083353c8  @ pool +0x20
 *   .word 0x0607f060  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821c8b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp4 = a1;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    uint32_t sp0 = r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = ext_08305298(0x083353c8u, 0x0607f060u, 3u, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r5;
    (void)sp0;
    (void)sp4;
    return r0;
}
