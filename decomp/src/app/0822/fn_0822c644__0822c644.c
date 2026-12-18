/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822c644 — S605 CM4 image, flash 0x0822C644, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822c644__0822c644.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   bl ext_0822b8b8
 *   rsb.w r0, r0, #0xf
 *   uxth r0, r0
 *   pop {r3, pc}
 *   .word 0x142356d8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b8b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822c644(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142356d8u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    r0 = ext_0822b8b8(r0, a1, a2, a3);
    r0 = 0xfu - r0;
    r0 = (uint16_t)r0;
    return r0;
}
