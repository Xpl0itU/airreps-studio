/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dbae0 — S605 CM4 image, flash 0x081DBAE0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbae0__081dbae0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   ldr r2, [r3, #0x4c]
 *   cbnz r0, .L81dbaf0_081dbae0
 *   orr.w r2, r2, #0x100000
 *   str r2, [r3, #0x4c]
 *   bx lr
 *   .L81dbaf0_081dbae0:
 *   orr.w r2, r2, #0x10000
 *   str r2, [r3, #0x4c]
 *   str r1, [r3, #0x50]
 *   bx lr
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
    if (a0 != 0) {
        r2 |= 0x10000U;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r2;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = a1;
        return a0;
    }
    r2 |= 0x100000U;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r2;
    return a0;
}
