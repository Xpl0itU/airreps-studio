/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cb170 — S705 CM4 image, flash 0x081CB170, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cb170__081cb170.c.
 *
 * Original disassembly:
 *   .L81cb170_081cb170:
 *   ldrb.w r2, [r0], #1
 *   ldrb.w r3, [r1], #1
 *   cmp r2, #1
 *   it hs
 *   cmphs r2, r3
 *   beq .L81cb170_081cb170
 *   subs r0, r2, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cb170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    for (;;) {
        r2 = *(uint8_t *)(uintptr_t)r0; r0 += 1;
        r3 = *(uint8_t *)(uintptr_t)r1; r1 += 1;
        if (!(r2 >= 1 && r2 == r3))
            break;
    }
    return r2 - r3;
}
