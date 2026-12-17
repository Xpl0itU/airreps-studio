/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833a2d8 — S605 CM4 image, flash 0x0833A2D8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833a2d8__0833a2d8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L833a2ec_0833a2d8
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x712
 *   add.w r0, r1, #0x3a
 *   bl ext_0833be04
 *   .L833a2ec_0833a2d8:
 *   ldr r0, [r4, #0x38]
 *   pop {r4, pc}
 *   .word 0x06016402  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833be04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833a2d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (r4 != 0) {
        goto L833a2ec_0833a2d8;
    }
    uint32_t r1 = 0x06016402u;
    uint32_t r2 = 0x712u;
    uint32_t r0 = r1 + 0x3a;
    (void)ext_0833be04(r0, r1, r2, a3);
L833a2ec_0833a2d8:
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
}
