/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08229a3c — S605 CM4 image, flash 0x08229A3C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08229a3c__08229a3c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   str r0, [r3, #4]
 *   strb r2, [r3, #8]
 *   strb r2, [r3]
 *   movs r0, #0
 *   bx lr
 *   .word 0x142355f8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08229a3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142355f8u;
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3) = (uint8_t)r2;
    return 0;
}
