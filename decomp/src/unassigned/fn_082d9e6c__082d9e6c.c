/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d9e6c — S705 CM4 image, flash 0x082D9E6C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d9e6c__082d9e6c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   movs r3, #0
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   bx lr
 *   .word 0x14245b14  @ pool +0x10
 *   .word 0x14245b10  @ pool +0x14
 *   .word 0x14245b0c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d9e6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14245b14;
    uint32_t r3 = 0;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245b10;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245b0c;
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
