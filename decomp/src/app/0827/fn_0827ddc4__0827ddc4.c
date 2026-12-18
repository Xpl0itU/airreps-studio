/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827ddc4 — S705 CM4 image, flash 0x0827DDC4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827ddc4__0827ddc4.c.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #1]
 *   ldrb r0, [r0]
 *   orr.w r0, r0, r2, lsl #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827ddc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0 = *(uint8_t *)(uintptr_t)a0;
    r0 = r0 | (r2 << 8);
    return r0;
}
