/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835d9c8 — S705 CM4 image, flash 0x0835D9C8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835d9c8__0835d9c8.c.
 *
 * Original disassembly:
 *   ldrd.w r3, r2, [r0]
 *   ldr r0, [r0, #8]
 *   add r3, r2
 *   add r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835d9c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r3 = r3 + r2;
    r0 = r0 + r3;
    return r0;
}
