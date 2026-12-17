/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826ed74 — S605 CM4 image, flash 0x0826ED74, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826ed74__0826ed74.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb r0, [r3]
 *   bx lr
 *   .word 0x14240f1c  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826ed74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r3 = 0x14240f1cu;
    return *(uint8_t *)(uintptr_t)r3;
}
