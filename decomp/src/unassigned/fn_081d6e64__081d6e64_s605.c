/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081d6e64 — S605 CM4 image, flash 0x081D6E64, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081d6e64__081d6e64.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3, #0x1a]
 *   ldr r1, [r3, #4]
 *   ldrb.w r3, [r3, #0x24]
 *   ldrb r0, [r1, r2]
 *   cmp r3, #7
 *   beq .L81d6e7a_081d6e64
 *   cmp r0, r3
 *   it lo
 *   movlo r0, r3
 *   bx lr
 *   .word 0x040243d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d6e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)0x040243d4 + 0x1a);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)0x040243d4 + 4);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x040243d4 + 0x24);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2);

    if (r3 == 7) {
        goto L81d6e7a_081d6e64;
    }
    if (r0 < r3) {
        r0 = r3;
    }
L81d6e7a_081d6e64:
    return r0;
}
