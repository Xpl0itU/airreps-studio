/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d1f84 — S705 CM4 image, flash 0x082D1F84, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d1f84__082d1f84.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movw.w r2, #0x1094
 *   ldrb r1, [r3, r2]
 *   cbz r1, .L82d1f9e_082d1f84
 *   movs r1, #0
 *   strb r1, [r3, r2]
 *   movs r2, #1
 *   ldrb r3, [r3]
 *   ldr r1, [pc, #0xc]
 *   mov r0, r2
 *   b.w ext_081fd324
 *   .L82d1f9e_082d1f84:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x1c
 *   .word 0x060cc7e7  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d1f84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98;
    uint32_t r2 = 0x1094;
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r2);
    if (r1 == 0) {
        return a0;
    }
    r1 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r2) = (uint8_t)r1;
    r2 = 1;
    r3 = *(uint8_t *)(uintptr_t)r3;
    r1 = 0x060cc7e7;
    uint32_t r0 = r2;
    return ext_081fd324(r0, r1, r2, r3);
}
