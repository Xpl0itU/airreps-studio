/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822b070 — S605 CM4 image, flash 0x0822B070, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822b070__0822b070.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r3, [r4, #4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08305298
 *   ldr r0, [r4, #4]
 *   pop {r4, pc}
 *   .word 0x14235614  @ pool +0x14
 *   .word 0x0609133b  @ pool +0x18
 *   .word 0x08334830  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822b070(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14235614u;
    uint32_t r1 = 0x0609133bu;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    uint32_t r0 = 0x08334830u;
    uint32_t r2 = 1;
    (void)ext_08305298(r0, r1, r2, r3);
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
}
