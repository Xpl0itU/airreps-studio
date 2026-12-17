/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 53 seeded input cases (75 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 53 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c1b44 — S605 CM4 image, flash 0x082C1B44, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c1b44__082c1b44.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82c1b48_082c1b44:
 *   cmp r2, r1
 *   bne .L82c1b4e_082c1b44
 *   bx lr
 *   .L82c1b4e_082c1b44:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82c1b48_082c1b44
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c1b44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    r2 = r2 + r1;
    r0 = r0 - 1;
L82c1b48_082c1b44:
    if (r2 != r1) {
        r2 = r2 - 1;
        r3 = *(uint8_t *)(uintptr_t)r2;
        r0 = r0 + 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
        goto L82c1b48_082c1b44;
    }
    return r0;
}
