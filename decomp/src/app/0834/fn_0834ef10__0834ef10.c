/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834ef10 — S605 CM4 image, flash 0x0834EF10, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834ef10__0834ef10.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movw.w r2, #0x101c
 *   ldr r2, [r3, r2]
 *   ldr r1, [r2, #0x20]
 *   movw.w r2, #0x105d
 *   str r1, [r3, r2]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834ef10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98u;
    uint32_t r2 = 0x101cu;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x20);
    r2 = 0x105du;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r2) = r1;
    return a0;
}
