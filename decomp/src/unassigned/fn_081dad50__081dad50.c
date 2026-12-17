/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dad50 — S605 CM4 image, flash 0x081DAD50, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dad50__081dad50.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   itttt ls
 *   ldrls r3, [pc, #0xc]
 *   ldrbls r3, [r3, r0]
 *   strbls r3, [r1]
 *   movls r0, #0
 *   it hi
 *   movhi.w r0, #-1
 *   bx lr
 *   .word 0x08308950  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dad50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        uint8_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x08308950 + a0);
        *(uint8_t *)(uintptr_t)a1 = r3;
        return 0;
    }
    return 0xffffffff;
}
