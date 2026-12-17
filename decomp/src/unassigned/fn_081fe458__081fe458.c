/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe458 — S605 CM4 image, flash 0x081FE458, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe458__081fe458.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   str r3, [r0]
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3]
 *   bx lr
 *   .word 0x142321a0  @ pool +0xc
 *   .word 0x142320c4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fe458(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142321a0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0) = r3;
    r3 = 0x142320c4u;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    return r0;
}
