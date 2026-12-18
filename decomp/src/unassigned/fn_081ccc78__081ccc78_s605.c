/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081ccc78 — S605 CM4 image, flash 0x081CCC78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081ccc78__081ccc78.c.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   bhi .L81ccc90_081ccc78
 *   ldr r3, [pc, #0x18]
 *   ldr.w r3, [r3, r0, lsl #2]
 *   movs r0, #0
 *   str r0, [r3, #8]
 *   ldr r2, [r3, #0x28]
 *   ldrb r1, [r3, #5]
 *   lsls r2, r1
 *   str r2, [r3, #0x50]
 *   bx lr
 *   .L81ccc90_081ccc78:
 *   mvn.w r0, #1
 *   bx lr
 *   .word 0x083082e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccc78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    if (a0 > 0x15u) {
        goto L81ccc90_081ccc78;
    }
    r3 = 0x083082e8u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
    a0 = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = a0;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x28);
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    {
        uint32_t sh = r1 & 0xffu;
        r2 = (sh >= 32u) ? 0u : (r2 << sh);
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
    return a0;
L81ccc90_081ccc78:
    return 0xfffffffeu;
}
