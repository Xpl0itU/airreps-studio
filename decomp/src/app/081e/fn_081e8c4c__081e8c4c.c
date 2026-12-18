/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e8c4c — S605 CM4 image, flash 0x081E8C4C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e8c4c__081e8c4c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r4, #0x1c
 *   mla.w r0, r4, r0, r3
 *   movs r3, #0xc
 *   ldr r0, [r0, #0x14]
 *   muls r1, r3, r1
 *   ldrh r3, [r0, r1]
 *   subs r2, r3, r2
 *   strh r2, [r0, r1]
 *   pop {r4, pc}
 *   .word 0x142301c0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    r3 = 0x142301c0u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r4 = 0x1c;
    r0 = r4 * r0 + r3;
    r3 = 0xc;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r1 = r3 * r1;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)(r0 + r1));
    r2 = r3 - r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)(r0 + r1)) = (uint16_t)r2;
    return r0;
}
