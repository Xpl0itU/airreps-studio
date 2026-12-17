/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dbaa4 — S605 CM4 image, flash 0x081DBAA4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbaa4__081dbaa4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #0x4c]
 *   cbz r0, .L81dbab4_081dbaa4
 *   orr.w r3, r3, #0x700
 *   .L81dbab0_081dbaa4:
 *   str r3, [r2, #0x4c]
 *   bx lr
 *   .L81dbab4_081dbaa4:
 *   bic.w r3, r3, #0x700
 *   b .L81dbab0_081dbaa4
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbaa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x4c);
    if (a0 == 0) {
        r3 &= ~0x700U;
    } else {
        r3 |= 0x700U;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x4c) = r3;
    return a0;
}
