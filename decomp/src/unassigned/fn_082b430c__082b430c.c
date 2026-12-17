/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b430c — S605 CM4 image, flash 0x082B430C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b430c__082b430c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb.w r4, [sp, #8]
 *   muls r2, r4, r2
 *   movw.w r4, #0x4e2
 *   muls r2, r4, r2
 *   cbnz r3, .L82b4322_082b430c
 *   subs r0, r1, r0
 *   .L82b431e_082b430c:
 *   add r0, r2
 *   pop {r4, pc}
 *   .L82b4322_082b430c:
 *   add r0, r1
 *   b .L82b431e_082b430c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b430c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp8 = 0;
    uint32_t r4 = sp8;
    uint32_t r2 = r4 * a2;
    r4 = 0x4e2;
    r2 = r4 * r2;
    uint32_t r0;
    if (a3 != 0) {
        r0 = a0 + a1;
    } else {
        r0 = a1 - a0;
    }
    r0 += r2;
    return r0;
}
