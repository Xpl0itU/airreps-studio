/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dbac0 — S705 CM4 image, flash 0x081DBAC0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dbac0__081dbac0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbnz r0, .L81dbad0_081dbac0
 *   ldr r2, [r3, #0x4c]
 *   orr.w r1, r2, r1, lsl #20
 *   str r1, [r3, #0x4c]
 *   bx lr
 *   .L81dbad0_081dbac0:
 *   ldr r1, [r3, #0x4c]
 *   orr.w r1, r1, #0x10000
 *   str r1, [r3, #0x4c]
 *   str r2, [r3, #0x50]
 *   bx lr
 *   .word 0x14206d88
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbac0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0x14206d88u;

    r3 = *(uint32_t *)(uintptr_t)r3;
    if (a0 != 0) {
        r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
        r1 = r1 | 0x10000u;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
        return a0;
    }

    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
    r1 = r2 | (r1 << 20);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
    return a0;
}
