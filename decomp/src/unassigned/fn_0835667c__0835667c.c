/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835667c — S705 CM4 image, flash 0x0835667C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835667c__0835667c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   str.w r0, [r3, #0x114]
 *   strh.w r1, [r3, #0x118]
 *   ldrb.w r2, [r3, #0x112]
 *   orr.w r2, r2, #2
 *   strb.w r2, [r3, #0x112]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835667c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x114) = a0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0x118) = (uint16_t)a1;
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x112);
    a2 = a2 | 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x112) = (uint8_t)a2;
    return a0;
}
