/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822f21c — S605 CM4 image, flash 0x0822F21C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822f21c__0822f21c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   subs r2, r0, #1
 *   movs r4, #0xa
 *   movs r0, #0
 *   .L822f224_0822f21c:
 *   ldrb.w r3, [r2, #1]!
 *   subs r3, #0x30
 *   uxtb r1, r3
 *   cmp r1, #9
 *   bls .L822f232_0822f21c
 *   pop {r4, pc}
 *   .L822f232_0822f21c:
 *   mla.w r0, r4, r0, r3
 *   b .L822f224_0822f21c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822f21c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 1;
    uint32_t r4 = 0xa;
    uint32_t r0 = 0;
    uint32_t r3;
    uint32_t r1;
L822f224_0822f21c:
    r2 = r2 + 1;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r3 = r3 - 0x30u;
    r1 = (uint8_t)r3;
    if (r1 > 9) {
        return r0;
    }
L822f232_0822f21c:
    r0 = r4 * r0 + r3;
    goto L822f224_0822f21c;
}
