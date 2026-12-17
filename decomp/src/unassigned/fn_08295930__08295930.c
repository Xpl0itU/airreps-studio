/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08295930 — S605 CM4 image, flash 0x08295930, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08295930__08295930.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   subs r3, r0, #1
 *   adds r0, #5
 *   .L8295936_08295930:
 *   cmp r3, r0
 *   bne .L8295944_08295930
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #6
 *   b.w ext_08305718
 *   .L8295944_08295930:
 *   ldrb.w r1, [r3, #1]!
 *   strb.w r1, [r2], #1
 *   b .L8295936_08295930
 *   .word 0x142414fd  @ pool +0x20
 *   .word 0x14208543  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x142414fd;
    uint32_t r3 = a0 - 1;
    uint32_t r0 = a0 + 5;
    uint32_t r1;
    for (;;) {
        if (r3 == r0) {
            r1 = 0x142414fd;
            r0 = 0x14208543;
            r2 = 6;
            return ext_08305718(r0, r1, r2, a3);
        }
        r3 = r3 + 1;
        r1 = *(uint8_t *)(uintptr_t)r3;
        *(uint8_t *)(uintptr_t)r2 = (uint8_t)r1;
        r2 = r2 + 1;
    }
}
