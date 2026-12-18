/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__081cb170 — S865 CM4 image, flash 0x081CB170, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cb170__081cb170.c.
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

uint32_t scan_loop__081cb170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3;

L81cb170_081cb170:
    r2 = *(uint8_t *)(uintptr_t)r0; /* ldrb.w r2, [r0], #1 */
    r0 = r0 + 1;
    r3 = *(uint8_t *)(uintptr_t)r1; /* ldrb.w r3, [r1], #1 */
    r1 = r1 + 1;
    if (r2 >= 1) {
        /* it hs; cmphs r2, r3 */
        if (r2 == r3) {
            goto L81cb170_081cb170;
        }
    }
    return r2 - r3;
}
