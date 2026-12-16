/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 54 seeded input cases (74 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 54 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827dcfe — S705 CM4 image, flash 0x0827DCFE, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827dcfe__0827dcfe.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L827dd02_0827dcfe:
 *   cmp r2, r1
 *   bne .L827dd08_0827dcfe
 *   bx lr
 *   .L827dd08_0827dcfe:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L827dd02_0827dcfe
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827dcfe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 1;
    uint32_t r1 = a1;
    uint32_t r2 = a2 + a1;
    uint32_t r3 = 0;
    for (;;) {
        if (r2 == r1) {
            return r0;
        }
        r2 = r2 - 1;
        r3 = *(uint8_t *)(uintptr_t)r2;
        r0 = r0 + 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    }
}
