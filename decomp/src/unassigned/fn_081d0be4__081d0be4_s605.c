/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d0be4 — S605 CM4 image, flash 0x081D0BE4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d0be4__081d0be4.c.
 *
 * Original disassembly:
 *   cmp r0, #0xa
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   ldrhi r0, [pc, #8]
 *   bx lr
 *   .word 0x08308850  @ pool +0x10
 *   .word 0x00061a80  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d0be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 0xa) {
        uint32_t r3 = 0x08308850;
        return *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
    }
    return 0x00061a80;
}
