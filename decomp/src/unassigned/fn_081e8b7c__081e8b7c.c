/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081e8b7c — S705 CM4 image, flash 0x081E8B7C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081e8b7c__081e8b7c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r2, #0x1c
 *   mla.w r0, r2, r0, r3
 *   ldr r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   add r1, r3
 *   cmp r1, r0
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .word 0x142306f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8b7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142306f8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r2 = 0x1c;
    uint32_t r0 = r2 * a0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    uint32_t r1 = a1 + r3;
    if (r1 > r0) {
        return 0;
    }
    return 1;
}
