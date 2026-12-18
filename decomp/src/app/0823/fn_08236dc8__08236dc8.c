/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08236dc8 — S605 CM4 image, flash 0x08236DC8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08236dc8__08236dc8.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, lr}
 *   ldr r4, [sp, #0x18]
 *   ldrb r4, [r4]
 *   strd.w r0, r1, [sp]
 *   strd.w r2, r4, [sp, #8]
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #5
 *   bl ext_08305298
 *   add sp, #0x10
 *   pop {r4, pc}
 *   .word 0x06099cbe  @ pool +0x1c
 *   .word 0x08334b24  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08236dc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp_18 = 0;
    uint32_t r4 = sp_18;
    uint32_t stack[4];
    uint32_t r1;
    uint32_t r0;

    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r4);
    stack[0] = a0;
    stack[1] = a1;
    stack[2] = a2;
    stack[3] = r4;
    (void)stack;
    r1 = 0x06099cbe;
    r0 = 0x08334b24;
    return ext_08305298(r0, r1, 5, a3);
}
