/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08335118 — S705 CM4 image, flash 0x08335118, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08335118__08335118.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r1, [r3]
 *   ldr r0, [r2, #0x18]
 *   ldr r2, [r3]
 *   ldr r3, [r1, #0x2c]
 *   rsb.w r3, r3, #0xf
 *   str r3, [r2, #0x18]
 *   bx lr
 *   .word 0x1420b498  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335118(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r3 = 0x1420b498;
    r2 = *(uint32_t *)(uintptr_t)r3;
    r1 = *(uint32_t *)(uintptr_t)r3;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x18);
    r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x2c);
    r3 = 0xf - r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x18) = r3;
    return r0;
}
