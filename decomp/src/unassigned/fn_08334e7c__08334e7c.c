/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08334e7c — S705 CM4 image, flash 0x08334E7C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08334e7c__08334e7c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cbz r3, .L8334e90_08334e7c
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cmp r3, #0
 *   ite eq
 *   moveq r0, #2
 *   movne r0, #0
 *   bx lr
 *   .L8334e90_08334e7c:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420b63c  @ pool +0x18
 *   .word 0x1420b5e4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08334e7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3, r0;
    r3 = *(uint32_t *)(uintptr_t)0x1420b63c;
    if (r3 == 0) goto L8334e90_08334e7c;
    r3 = *(uint32_t *)(uintptr_t)0x1420b5e4;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 == 0) r0 = 2;
    else r0 = 0;
    return r0;
L8334e90_08334e7c:
    r0 = 1;
    return r0;
}
