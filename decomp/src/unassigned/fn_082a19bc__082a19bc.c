/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082a19bc — S605 CM4 image, flash 0x082A19BC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082a19bc__082a19bc.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   adds r0, #3
 *   .L82a19c0_082a19bc:
 *   cmp r3, #0x29
 *   bne .L82a19c6_082a19bc
 *   bx lr
 *   .L82a19c6_082a19bc:
 *   ldrsb r2, [r1, r3]
 *   cmp r2, #0x7f
 *   it ne
 *   strbne r2, [r0, r3]
 *   adds r3, #1
 *   b .L82a19c0_082a19bc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082a19bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    uint32_t r0 = a0 + 3;
    int32_t r2;
L82a19c0_082a19bc:
    if (r3 != 0x29) {
        r2 = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)a1 + r3);
        if (r2 != 0x7f) {
            *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3) = (uint8_t)r2;
        }
        r3 = r3 + 1;
        goto L82a19c0_082a19bc;
    }
    return r0;
}
