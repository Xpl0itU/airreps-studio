/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835a2a0 — S605 CM4 image, flash 0x0835A2A0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835a2a0__0835a2a0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrh.w r0, [r3, #0x120]
 *   uxth r0, r0
 *   bx lr
 *   .word 0xb0010000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835a2a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x120);

    return r0 & 0xffffu;
}
