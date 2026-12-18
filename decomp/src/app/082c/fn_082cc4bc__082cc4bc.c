/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cc4bc — S705 CM4 image, flash 0x082CC4BC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cc4bc__082cc4bc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r3, [r3]
 *   strb r0, [r3, #1]
 *   bx lr
 *   .word 0x14244654  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc4bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = 0x14244654;
    r3 = *(uint32_t *)(uintptr_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a0;
    return a0;
}
