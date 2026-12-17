/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08361cf8 — S605 CM4 image, flash 0x08361CF8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08361cf8__08361cf8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrh.w r2, [r1, r0, lsl #1]
 *   strb r0, [r3]
 *   ldr r3, [pc, #0x14]
 *   strh r2, [r3]
 *   cbnz r0, .L8361d0c_08361cf8
 *   ldrh r0, [r1]
 *   b.w ext_08361b10
 *   .L8361d0c_08361cf8:
 *   ldrh r0, [r1, #2]
 *   b.w ext_08361c04
 *   .word 0x14208a9c  @ pool +0x1c
 *   .word 0x14208a9e  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08361b10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361c04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08361cf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14208a9cu;
    uint32_t r2 = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)a1 + (a0 << 1));
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
    r3 = 0x14208a9eu;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r2;
    if (a0 != 0) {
        uint32_t r0 = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
        return ext_08361c04(r0, a1, r2, r3);
    }
    uint32_t r0 = (uint32_t)*(uint16_t *)(uintptr_t)a1;
    return ext_08361b10(r0, a1, r2, r3);
}
