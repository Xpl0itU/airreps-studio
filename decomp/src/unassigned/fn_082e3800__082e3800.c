/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e3800 — S605 CM4 image, flash 0x082E3800, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e3800__082e3800.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0
 *   strb.w r2, [r3, #0x705]
 *   strb.w r2, [r3, #0x68d]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e3800(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x705) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x68d) = (uint8_t)r2;
    return a0;
}
