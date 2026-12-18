/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d9b74 — S605 CM4 image, flash 0x081D9B74, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9b74__081d9b74.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strh r2, [r0, #0xc]
 *   str r3, [r0, #4]
 *   udiv.w r2, r1, r2
 *   strh r2, [r0, #0xe]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9b74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint16_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    r2 = (r2 == 0) ? 0 : (a1 / r2);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint16_t)r2;
    return a0;
}
