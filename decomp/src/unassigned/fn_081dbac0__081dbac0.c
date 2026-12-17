/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dbac0 — S605 CM4 image, flash 0x081DBAC0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbac0__081dbac0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r2, r0, #0xc
 *   ldr r3, [r4, #0x34]
 *   orr.w r0, r2, r0, lsl #8
 *   cbz r1, .L81dbad6_081dbac0
 *   orrs r3, r0
 *   .L81dbad2_081dbac0:
 *   str r3, [r4, #0x34]
 *   pop {r4, pc}
 *   .L81dbad6_081dbac0:
 *   bic.w r3, r3, r0
 *   b .L81dbad2_081dbac0
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbac0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = a0 << 0xc;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34);
    uint32_t r0 = r2 | (a0 << 8);
    if (a1 == 0) {
        r3 &= ~r0;
    } else {
        r3 |= r0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34) = r3;
    return r0;
}
