/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 54 seeded input cases (74 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 54 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825a378 — S605 CM4 image, flash 0x0825A378, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825a378__0825a378.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   movs r3, #0
 *   movs r5, #0x2a
 *   .L825a37e_0825a378:
 *   cmp r3, r2
 *   bne .L825a384_0825a378
 *   pop {r4, r5, r6, pc}
 *   .L825a384_0825a378:
 *   ldrb r4, [r0, r3]
 *   sub.w r6, r4, #0x30
 *   cmp r6, #0x4a
 *   ite hi
 *   strbhi r5, [r1, r3]
 *   strbls r4, [r1, r3]
 *   adds r3, #1
 *   b .L825a37e_0825a378
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825a378(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0;
    uint32_t r4, r5, r6;
    r5 = 0x2au;
L825a37e_0825a378:
    if (r3 == r2) {
        return r0;
    }
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3);
    r6 = r4 - 0x30u;
    if (r6 > 0x4au) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r3) = (uint8_t)r5;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r3) = (uint8_t)r4;
    }
    r3 = r3 + 1u;
    goto L825a37e_0825a378;
}
