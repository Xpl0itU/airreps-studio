/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082a439c — S705 CM4 image, flash 0x082A439C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082a439c__082a439c.c.
 *
 * Original disassembly:
 *   ldr r2, [r0, #4]
 *   ldr r3, [r0]
 *   orrs r3, r2
 *   ldr r2, [r0, #8]
 *   orrs r3, r2
 *   ldr r2, [r0, #0xc]
 *   orrs r3, r2
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082a439c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    r3 |= r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r3 |= r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 |= r2;
    return r3 == 0 ? 1 : 0;
}
