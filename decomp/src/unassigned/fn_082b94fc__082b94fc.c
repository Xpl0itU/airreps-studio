/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_082b94fc — S705 CM4 image, flash 0x082B94FC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_082b94fc__082b94fc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_08301ba8
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   movs r2, #1
 *   strb.w r4, [r3, #0xc0]
 *   strb.w r2, [r3, #0x251]
 *   pop {r4, pc}
 *   .word 0x142428e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b94fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_08301ba8(a0, a1, a2, a3);
    uint32_t r3 = 0x142428e8u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc0) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x251) = (uint8_t)r2;
    return r0;
}
