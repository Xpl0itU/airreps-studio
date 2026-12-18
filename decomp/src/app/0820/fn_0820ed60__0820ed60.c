/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820ed60 — S705 CM4 image, flash 0x0820ED60, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820ed60__0820ed60.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L820ed74_0820ed60
 *   ldr r1, [pc, #0x10]
 *   mov.w r2, #0x12a
 *   add.w r0, r1, #0x4d
 *   bl ext_08264098
 *   0ed74_0820ed60:
 *   ldrb r0, [r4, #0xa]
 *   pop {r4, pc}
 *   .word 0x06072c2d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ed60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3 = a3, r4;
    r4 = r0;
    if (r0 != 0) goto L820ed74_0820ed60;
    r1 = 0x06072c2d;
    r2 = 0x12a;
    r0 = r1 + 0x4d;
    (void)ext_08264098(r0, r1, r2, r3);
L820ed74_0820ed60:
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0xa);
    return r0;
}
