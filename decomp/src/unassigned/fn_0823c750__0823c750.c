/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823c750 — S705 CM4 image, flash 0x0823C750, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823c750__0823c750.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldr r3, [r2]
 *   add.w r4, r1, r3, lsl #3
 *   str r0, [r4, #4]
 *   movs r0, #1
 *   strb.w r0, [r1, r3, lsl #3]
 *   add r3, r0
 *   str r3, [r2]
 *   movs r0, #0
 *   pop {r4, pc}
 *   .word 0x1423a0a0  @ pool +0x1c
 *   .word 0x1423a190  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823c750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    r2 = 0x1423a0a0;
    r1 = 0x1423a190;
    r3 = *(uint32_t *)(uintptr_t)r2;
    r4 = r1 + (r3 << 3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = a0;
    r0 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + (r3 << 3)) = (uint8_t)r0;
    r3 = r3 + r0;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r0 = 0;
    return r0;
}
