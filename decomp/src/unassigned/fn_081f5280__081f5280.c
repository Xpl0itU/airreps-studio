/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081f5280 — S605 CM4 image, flash 0x081F5280, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s605-regen/fn_081f5280__081f5280.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   cbz r3, .L81f5288_081f5280
 *   strh r0, [r3, #6]
 *   .L81f5288_081f5280:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f5280(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142315c4;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 != 0) {
        *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint16_t)a0;
    }
    return a0;
}
