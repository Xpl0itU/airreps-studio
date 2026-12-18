/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835bc9c — S705 CM4 image, flash 0x0835BC9C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835bc9c__0835bc9c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   mov.w r3, #-1
 *   str.w r3, [r2, #0x90c]
 *   ldr r2, [pc, #8]
 *   str r3, [r2]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x10
 *   .word 0x14209084  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835bc9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0xffffffffu;
    *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x90c) = r3;
    *(uint32_t *)(uintptr_t)0x14209084 = r3;
    return r0;
}
