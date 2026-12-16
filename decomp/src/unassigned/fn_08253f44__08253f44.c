/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08253f44 — S705 CM4 image, flash 0x08253F44, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253f44__08253f44.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r3, [r3]
 *   cmp r3, #1
 *   itttt eq
 *   ldreq r2, [pc, #0x10]
 *   ldreq r2, [r2, #0x44]
 *   ldrbeq r2, [r2]
 *   strbeq r2, [r0]
 *   ite eq
 *   moveq r0, r3
 *   movne r0, #0
 *   bx lr
 *   .word 0x1423ad04  @ pool +0x18
 *   .word 0x1423acbc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1423ad04;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 1) {
        r2 = 0x1423acbc;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x44);
        r2 = *(uint8_t *)(uintptr_t)r2;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r2;
        r0 = r3;
    } else {
        r0 = 0;
    }
    return r0;
}
