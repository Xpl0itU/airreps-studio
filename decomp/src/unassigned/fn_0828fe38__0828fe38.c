/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828fe38 — S605 CM4 image, flash 0x0828FE38, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828fe38__0828fe38.c.
 *
 * Original disassembly:
 *   cbz r0, .L828fe44_0828fe38
 *   ldrh r3, [r0, #0x24]
 *   asr.w r1, r3, r1
 *   and.w r0, r1, #1
 *   .L828fe44_0828fe38:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828fe38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u) {
        return a0;
    }
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    int32_t v = (int32_t)r3;
    uint32_t sh = a1 & 0xffu;
    int32_t r1;
    if (sh >= 32u) {
        r1 = (v < 0) ? -1 : 0;
    } else {
        r1 = v >> sh;
    }
    return ((uint32_t)r1) & 1u;
}
