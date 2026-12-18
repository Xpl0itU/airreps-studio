/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c984c — S605 CM4 image, flash 0x082C984C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c984c__082c984c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r0, #0x257]
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldrh r2, [r3]
 *   strh.w r2, [r0, #0x258]
 *   ldrh r3, [r3, #2]
 *   strh.w r3, [r0, #0x25a]
 *   bx lr
 *   .word 0x142429fc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c984c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x257) = 0;
    r3 = *(uint32_t *)(uintptr_t)0x142429fcu;
    r2 = *(uint16_t *)(uintptr_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x258) = (uint16_t)r2;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 2);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x25a) = (uint16_t)r3;
    return a0;
}
