/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081d7694 — S605 CM4 image, flash 0x081D7694, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081d7694__081d7694.c.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxtb r0, r0
 *   cmp r0, #0xb
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   movhi.w r0, #0x1f40
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d7694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (uint8_t)(a0 - 1);

    if (r0 <= 0xb) {
        uint32_t r3 = 0x083088c4;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r0 * 4);
    } else {
        r0 = 0x1f40;
    }
    return r0;
}
