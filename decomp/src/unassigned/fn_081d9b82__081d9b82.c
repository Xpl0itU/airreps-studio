/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d9b82 — S605 CM4 image, flash 0x081D9B82, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9b82__081d9b82.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r1, .L81d9b94_081d9b82
 *   mov.w r0, #0x208
 *   bl ext_082e49a8
 *   str r0, [r4, #0x1c]
 *   pop {r4, pc}
 *   .L81d9b94_081d9b82:
 *   pop.w {r4, lr}
 *   b.w ext_081d9240
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e49a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9b82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a1 == 0) {
        return ext_081d9240(a0, a1, a2, a3);
    }
    uint32_t r0 = ext_082e49a8(0x208, a1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r0;
    return r0;
}
