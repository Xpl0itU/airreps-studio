/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827dd20 — S705 CM4 image, flash 0x0827DD20, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827dd20__0827dd20.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r3, r0, #1
 *   subs r1, #1
 *   adds r0, #0xf
 *   .L827dd28_0827dd20:
 *   cmp r3, r0
 *   bne .L827dd2e_0827dd20
 *   pop {r4, pc}
 *   .L827dd2e_0827dd20:
 *   ldrb.w r2, [r3, #1]!
 *   ldrb.w r4, [r1, #1]!
 *   eors r2, r4
 *   strb r2, [r3]
 *   b .L827dd28_0827dd20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827dd20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 0xf;
    uint32_t r1 = a1 - 1;
    uint32_t r3 = a0 - 1;
    uint32_t r2 = 0;
    uint32_t r4 = 0;
    for (;;) {
        if (r3 == r0) {
            return r0;
        }
        r3 = r3 + 1;
        r2 = *(uint8_t *)(uintptr_t)r3;
        r1 = r1 + 1;
        r4 = *(uint8_t *)(uintptr_t)r1;
        r2 = r2 ^ r4;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    }
}
