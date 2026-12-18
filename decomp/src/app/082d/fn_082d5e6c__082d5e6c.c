/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d5e6c — S705 CM4 image, flash 0x082D5E6C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d5e6c__082d5e6c.c.
 *
 * Original disassembly:
 *   ands.w r0, r0, #1
 *   beq .L82d5e82_082d5e6c
 *   ldr r3, [pc, #0x10]
 *   ldrb.w r0, [r3, #0x357]
 *   cbz r0, .L82d5e82_082d5e6c
 *   subs r0, #1
 *   strb.w r0, [r3, #0x357]
 *   movs r0, #1
 *   .L82d5e82_082d5e6c:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d5e6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & 1;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = 0x04025b98;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357);
    if (r0 == 0) {
        return r0;
    }
    r0 = r0 - 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357) = (uint8_t)r0;
    return 1;
}
