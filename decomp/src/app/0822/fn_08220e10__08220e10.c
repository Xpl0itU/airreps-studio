/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08220e10 — S705 CM4 image, flash 0x08220E10, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08220e10__08220e10.c.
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
 *   bl ext_08302348
 *   strb r4, [r5]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14234b7d  @ pool +0x1c
 *   .word 0x06084903  @ pool +0x20
 *   .word 0x08330a30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220e10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x14234b7d;
    uint32_t r1 = 0x06084903;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r5;
    uint32_t sp0 = r3;
    uint32_t r4 = a0;
    (void)sp0;
    r3 = a0;
    uint32_t r0 = ext_08302348(0x08330a30, r1, 2, r3);
    *(uint8_t *)(uintptr_t)r5 = (uint8_t)r4;
    return r0;
}
