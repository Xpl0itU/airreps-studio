/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082228c8 — S605 CM4 image, flash 0x082228C8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082228c8__082228c8.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r1, [pc, #0x1c]
 *   ldrb r3, [r4, #0x1d]
 *   str r3, [sp]
 *   ldr r3, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x27]
 *   movs r2, #2
 *   bl ext_08305298
 *   ldrb r0, [r4, #0x1d]
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x14234b56  @ pool +0x20
 *   .word 0x06085f9b  @ pool +0x24
 *   .word 0x14234b26  @ pool +0x28
 *   .word 0x08334bb0  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082228c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234b56u;
    uint32_t r1 = 0x06085f9bu;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1d);
    uint32_t sp0 = r3;
    (void)sp0;
    r3 = 0x14234b26u;
    uint32_t r0 = 0x08334bb0u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x27);
    uint32_t r2 = 2;
    (void)ext_08305298(r0, r1, r2, r3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1d);
    return r0;
}
