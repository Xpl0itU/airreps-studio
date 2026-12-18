/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834b872 — S605 CM4 image, flash 0x0834B872, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834b872__0834b872.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #2]
 *   ldrb r2, [r0, #1]
 *   lsrs r3, r3, #2
 *   and.w r2, r2, #7
 *   adds r3, #4
 *   add.w r0, r3, r2, lsl #6
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834b872(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    r3 = r3 >> 2;
    r2 = r2 & 7u;
    r3 = r3 + 4u;
    uint32_t r0 = r3 + (r2 << 6);
    return r0;
}
