/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e9914 — S605 CM4 image, flash 0x081E9914, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e9914__081e9914.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   movs r3, #0
 *   str r3, [r0]
 *   strh r3, [r0, #4]
 *   str r3, [r0, #8]
 *   bx lr
 *   .word 0x14230310  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e9914(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a3;
    r0 = 0x14230310u;
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint16_t)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r3;
    return r0;
}
