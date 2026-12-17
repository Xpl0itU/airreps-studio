/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08221ac4 — S605 CM4 image, flash 0x08221AC4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08221ac4__08221ac4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb r3, [r4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08305298
 *   ldrb r0, [r4]
 *   pop {r4, pc}
 *   .word 0x14234b01  @ pool +0x14
 *   .word 0x060852e5  @ pool +0x18
 *   .word 0x08334bb0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221ac4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r4 = 0x14234b01u;
    r1 = 0x060852e5u;
    r3 = *(uint8_t *)(uintptr_t)r4;
    r0 = 0x08334bb0u;
    r2 = 1;
    r0 = ext_08305298(r0, r1, r2, r3);
    r0 = *(uint8_t *)(uintptr_t)r4;
    return r0;
}
