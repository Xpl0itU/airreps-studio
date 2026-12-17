/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08276aa8 — S605 CM4 image, flash 0x08276AA8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08276aa8__08276aa8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr.w r3, [r3, #0x1b0]
 *   ldrb r2, [r3, #1]
 *   b.w ext_08276250
 *   .word 0x14241014  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08276250(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276aa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241014u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1b0);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_08276250(a0, a1, r2, r3);
}
