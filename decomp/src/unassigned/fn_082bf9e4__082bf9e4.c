/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 50 seeded input cases (78 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 50 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082bf9e4 — S705 CM4 image, flash 0x082BF9E4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082bf9e4__082bf9e4.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82bf9e8_082bf9e4:
 *   cmp r2, r1
 *   bne .L82bf9ee_082bf9e4
 *   bx lr
 *   .L82bf9ee_082bf9e4:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82bf9e8_082bf9e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082bf9e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2 + a1;
    uint32_t r3;
    r0 = r0 - 1;
L82bf9e8_082bf9e4:
    if (r2 == r1) {
        return r0;
    }
    r2 = r2 - 1;
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1;
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82bf9e8_082bf9e4;
}
