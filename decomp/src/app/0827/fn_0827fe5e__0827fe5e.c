/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 52 seeded input cases (76 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 52 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827fe5e — S605 CM4 image, flash 0x0827FE5E, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827fe5e__0827fe5e.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L827fe62_0827fe5e:
 *   cmp r2, r1
 *   bne .L827fe68_0827fe5e
 *   bx lr
 *   .L827fe68_0827fe5e:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L827fe62_0827fe5e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827fe5e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 1u;
    uint32_t r2 = a2 + a1;
    uint32_t r3;

    for (;;) {
        if (r2 == a1) {
            return r0;
        }
        r2 = r2 - 1u;
        r3 = *(uint8_t *)(uintptr_t)r2;
        r0 = r0 + 1u;
        *(uint8_t *)(uintptr_t)r0 = r3;
    }
}
