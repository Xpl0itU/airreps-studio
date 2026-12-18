/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081d7418 — S605 CM4 image, flash 0x081D7418, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081d7418__081d7418.c.
 *
 * Original disassembly:
 *   cmp r0, #0xc
 *   ittte ls
 *   ldrls r3, [pc, #0xc]
 *   strbls.w r0, [r3, #0x38]
 *   movls r0, #0
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x14209dc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d7418(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r0 = 0;

    if (a0 <= 0xcu) {
        r3 = 0x14209dc0u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x38) = (uint8_t)a0;
        r0 = 0;
    } else {
        r0 = ~1u;
    }
    return r0;
}
