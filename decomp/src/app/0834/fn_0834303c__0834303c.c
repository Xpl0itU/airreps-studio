/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834303c — S605 CM4 image, flash 0x0834303C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834303c__0834303c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L834304e_0834303c
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movw.w r2, #0x454
 *   bl ext_0836252c
 *   .L834304e_0834303c:
 *   ldrb r0, [r4, #8]
 *   pop {r4, pc}
 *   .word 0x0832a72f  @ pool +0x18
 *   .word 0x0832a699  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0836252c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834303c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (r4 == 0) {
        uint32_t r1 = 0x0832a72fu;
        uint32_t r0 = 0x0832a699u;
        uint32_t r2 = 0x454;
        (void)ext_0836252c(r0, r1, r2, a3);
    }
L834304e_0834303c:
    return (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)r4 + 8);
}
