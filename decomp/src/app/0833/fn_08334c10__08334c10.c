/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08334c10 — S705 CM4 image, flash 0x08334C10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08334c10__08334c10.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   str r3, [r0]
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   str r3, [r0, #4]
 *   bx lr
 *   .word 0x1420b620  @ pool +0x10
 *   .word 0x1420b668  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = *(uint32_t *)(uintptr_t)0x1420b620;
    *(uint32_t *)(uintptr_t)a0 = r3;
    r3 = *(uint32_t *)(uintptr_t)0x1420b668;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    return a0;
}
