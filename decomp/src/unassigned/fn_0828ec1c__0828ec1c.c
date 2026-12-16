/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828ec1c — S705 CM4 image, flash 0x0828EC1C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828ec1c__0828ec1c.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r2, #3
 *   mov r4, r0
 *   movs r3, #0x48
 *   movs r5, #0
 *   strb r3, [r0, #1]
 *   strb r5, [r0, #2]
 *   ldr r1, [pc, #0xc]
 *   add r0, r2
 *   bl ext_08301508
 *   strb r5, [r4, #7]
 *   pop {r3, r4, r5, pc}
 *   .word 0x083260b2  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828ec1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = 0x48;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2) = 0;
    r0 = ext_08301508(a0 + 3, 0x083260b2, 3, 0x48);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 7) = 0;
    return r0;
}
