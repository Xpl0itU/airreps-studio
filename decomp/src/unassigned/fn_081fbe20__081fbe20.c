/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fbe20 — S605 CM4 image, flash 0x081FBE20, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbe20__081fbe20.c.
 *
 * Original disassembly:
 *   asrs r2, r1, #5
 *   movs r3, #1
 *   ldr.w r0, [r0, r2, lsl #2]
 *   and.w r1, r1, #0x1f
 *   lsl.w r1, r3, r1
 *   ands r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbe20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r2 = (uint32_t)((int32_t)a1 >> 5);
    uint32_t r3 = 1;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r2 << 2));

    r1 = r1 & 0x1fu;
    r1 = r3 << r1;
    r0 = r0 & r1;
    return r0;
}
