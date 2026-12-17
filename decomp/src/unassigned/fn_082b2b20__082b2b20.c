/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 52 seeded input cases (76 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 52 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b2b20 — S605 CM4 image, flash 0x082B2B20, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b2b20__082b2b20.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82b2b24_082b2b20:
 *   cmp r2, r1
 *   bne .L82b2b2a_082b2b20
 *   bx lr
 *   .L82b2b2a_082b2b20:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82b2b24_082b2b20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b2b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    while (1) {
        if (r2 == a1) {
            return r0;
        }
        r2 -= 1;
        uint32_t r3 = *(uint8_t *)(uintptr_t)r2;
        r0 += 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    }
}
