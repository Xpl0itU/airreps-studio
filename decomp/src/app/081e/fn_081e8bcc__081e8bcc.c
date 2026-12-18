/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081e8bcc — S705 CM4 image, flash 0x081E8BCC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081e8bcc__081e8bcc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r4, #0x1c
 *   mla.w r0, r4, r0, r3
 *   ldr r3, [r0, #0x14]
 *   movs r0, #0xc
 *   mla.w r1, r0, r1, r3
 *   ldrh r3, [r1, #2]
 *   add r2, r3
 *   strh r2, [r1, #2]
 *   pop {r4, pc}
 *   .word 0x142306f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    r3 = 0x142306f8u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r4 = 0x1c;
    r0 = r4 * a0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r0 = 0xc;
    r1 = r0 * a1 + r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 2);
    r2 = a2 + r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 2) = (uint16_t)r2;
    return r0;
}
