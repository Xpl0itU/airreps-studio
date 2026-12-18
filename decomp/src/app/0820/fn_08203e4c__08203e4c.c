/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08203e4c — S705 CM4 image, flash 0x08203E4C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08203e4c__08203e4c.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0xc]
 *   ldr r3, [pc, #0x10]
 *   str r3, [r0]
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3]
 *   strb r3, [r0, #4]
 *   bx lr
 *   .word 0x142328e8  @ pool +0x10
 *   .word 0x1420709c  @ pool +0x14
 *   .word 0x142328f1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08203e4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x142328e8;
    uint32_t r3 = 0x1420709c;
    *(uint32_t *)(uintptr_t)r0 = r3;
    r3 = 0x142328f1;
    r3 = *(uint8_t *)(uintptr_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
    return r0;
}
