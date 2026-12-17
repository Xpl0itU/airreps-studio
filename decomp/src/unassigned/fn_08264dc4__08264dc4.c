/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08264dc4 — S605 CM4 image, flash 0x08264DC4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08264dc4__08264dc4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [pc, #0x14]
 *   .L8264dc8_08264dc4:
 *   cmp r3, r2
 *   bne .L8264dce_08264dc4
 *   bx lr
 *   .L8264dce_08264dc4:
 *   ldrb.w r1, [r3], #1
 *   strb.w r1, [r0], #1
 *   b .L8264dc8_08264dc4
 *   .word 0xa20a0720  @ pool +0x14
 *   .word 0xa20a0730  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08264dc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0xa20a0720u;
    uint32_t r2 = 0xa20a0730u;
    while (r3 != r2) {
        uint32_t r1 = *(uint8_t *)(uintptr_t)r3;
        r3 += 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r1;
        r0 += 1;
    }
    return r0;
}
