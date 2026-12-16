/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e1d28 — S705 CM4 image, flash 0x081E1D28, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e1d28__081e1d28.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   mvn.w r2, #0xff000000
 *   str r2, [r3, #0x78]
 *   subs r2, #0xff
 *   str r2, [r3, #0x74]
 *   bx lr
 *   .word 0x14206d94  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e1d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d94;
    uint32_t r2 = ~0xff000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x78) = r2;
    r2 = r2 - 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x74) = r2;
    return a0;
}
