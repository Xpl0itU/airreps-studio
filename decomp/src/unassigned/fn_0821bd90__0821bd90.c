/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0821bd90 — S705 CM4 image, flash 0x0821BD90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821bd90__0821bd90.c.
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
 *   bl ext_08302348
 *   strb r5, [r4, #0x1c]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x0833122c  @ pool +0x20
 *   .word 0x0607e87d  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821bd90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    uint32_t r0 = 0x0833122c;
    uint32_t r1 = 0x0607e87d;
    uint32_t r2 = 3;
    uint32_t ret = ext_08302348(r0, r1, r2, r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r5;
    return ret;
}
