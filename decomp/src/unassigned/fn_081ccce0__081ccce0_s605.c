/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081ccce0 — S605 CM4 image, flash 0x081CCCE0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081ccce0__081ccce0.c.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   itttt ls
 *   ldrls r3, [pc, #0x10]
 *   ldrls r3, [r3, r0, lsl #2]
 *   movls r2, #1
 *   movls r0, #0
 *   ite ls
 *   strbls r2, [r3, #7]
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x083082e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;
    if (a0 <= 0x15u) {
        r3 = *(uint32_t *)(uintptr_t)((uint8_t *)(uintptr_t)0x083082e8u + (a0 << 2));
        r2 = 1u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = r2;
        a0 = 0;
    } else {
        a0 = 0xfffffffeu;
    }
    return a0;
}
