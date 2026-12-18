/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829172c — S705 CM4 image, flash 0x0829172C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829172c__0829172c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldrb r3, [r5, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_081fc2f0
 *   strb r4, [r5, #0x10]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14241458  @ pool +0x1c
 *   .word 0x06030ee9  @ pool +0x20
 *   .word 0x083261e0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829172c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 0x10);
    uint32_t r0 = ext_081fc2f0(0x083261e0, 0x06030ee9, 2, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 0x10) = (uint8_t)a0;
    return r0;
}
