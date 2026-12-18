/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d9cb8 — S605 CM4 image, flash 0x081D9CB8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9cb8__081d9cb8.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movw.w r3, #0xfe6c
 *   str r0, [r2, r3]
 *   movs r0, #0
 *   bx lr
 *   .word 0x0424a400  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9cb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)0x0424a400 + 0xfe6c) = a0;
    return 0;
}
