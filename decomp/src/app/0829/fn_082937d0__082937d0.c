/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082937d0 — S705 CM4 image, flash 0x082937D0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082937d0__082937d0.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   subs r3, r0, #1
 *   adds r0, #5
 *   .L82937d6_082937d0:
 *   cmp r3, r0
 *   bne .L82937e4_082937d0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #6
 *   b.w ext_08301508
 *   .L82937e4_082937d0:
 *   ldrb.w r1, [r3, #1]!
 *   strb.w r1, [r2], #1
 *   b .L82937d6_082937d0
 *   .word 0x1424151d  @ pool +0x20
 *   .word 0x14208b43  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082937d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0x1424151d;
    uint32_t r3 = r0 - 1;
    r0 += 5;
L82937d6_082937d0:
    if (r3 != r0) {
        r3 += 1;
        uint32_t r1 = *(uint8_t *)(uintptr_t)r3;
        *(uint8_t *)(uintptr_t)r2 = (uint8_t)r1;
        r2 += 1;
        goto L82937d6_082937d0;
    }
    return ext_08301508(0x14208b43, 0x1424151d, 6, r3);
}
