/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833f768 — S705 CM4 image, flash 0x0833F768, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833f768__0833f768.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r2]
 *   lsrs r0, r3, #0x1d
 *   eor.w r0, r0, r3, lsr #31
 *   eor.w r0, r0, r3, lsr #26
 *   and.w r0, r0, #1
 *   orr.w r0, r0, r3, lsl #1
 *   str r0, [r2]
 *   bx lr
 *   .word 0x14208ca4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833f768(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14208ca4;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    uint32_t r0 = r3 >> 0x1d;
    r0 ^= r3 >> 31;
    r0 ^= r3 >> 26;
    r0 &= 1;
    r0 |= r3 << 1;
    *(uint32_t *)(uintptr_t)r2 = r0;
    return r0;
}
