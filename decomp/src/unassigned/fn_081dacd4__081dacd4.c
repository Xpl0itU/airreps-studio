/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dacd4 — S605 CM4 image, flash 0x081DACD4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dacd4__081dacd4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   mov.w r2, #0x8000
 *   str r2, [r3, #0x20]
 *   movs r2, #0
 *   str r2, [r3, #0x18]
 *   movs r0, #0x10
 *   b.w ext_081e10e8
 *   .word 0xa0010100  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e10e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dacd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)0xa0010100 + 0x20) = 0x8000;
    *(uint32_t *)((uint8_t *)(uintptr_t)0xa0010100 + 0x18) = 0;
    return ext_081e10e8(0x10, a1, 0, 0xa0010100);
}
