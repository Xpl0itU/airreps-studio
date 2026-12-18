/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835a31c — S605 CM4 image, flash 0x0835A31C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835a31c__0835a31c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r0, #4]
 *   str.w r2, [r3, #0x114]
 *   ldrh r2, [r0]
 *   strh.w r2, [r3, #0x118]
 *   ldrb.w r2, [r3, #0x112]
 *   orr.w r2, r2, #2
 *   strb.w r2, [r3, #0x112]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835a31c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);

    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x114) = r2;
    r2 = *(uint16_t *)(uintptr_t)a0;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x118) = (uint16_t)r2;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x112);
    r2 |= 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x112) = (uint8_t)r2;
    return a0;
}
