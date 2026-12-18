/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08221930 — S605 CM4 image, flash 0x08221930, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08221930__08221930.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r5]
 *   str r3, [sp]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #2
 *   ldr r0, [pc, #0x10]
 *   bl ext_08305298
 *   strb r4, [r5]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14234b01  @ pool +0x1c
 *   .word 0x060850e6  @ pool +0x20
 *   .word 0x08334bb0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t slot = 0;
    r5 = 0x14234b01u;
    r1 = 0x060850e6u;
    r3 = *(uint8_t *)(uintptr_t)r5;
    slot = r3;
    r4 = r0;
    r3 = r0;
    r2 = 2;
    r0 = 0x08334bb0u;
    r0 = ext_08305298(r0, r1, r2, r3);
    *(uint8_t *)(uintptr_t)r5 = (uint8_t)r4;
    return r0;
}
