/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dc0e0 — S705 CM4 image, flash 0x081DC0E0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dc0e0__081dc0e0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081dbae0
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldr.w r0, [r3, #0x84]
 *   sbfx.w r0, r0, #0, #9
 *   pop {r3, pc}
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbae0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dc0e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081dbae0(a0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x84);
    r0 &= 0x1ffu;
    if (r0 & 0x100u)
        r0 |= 0xfffffe00u;
    return r0;
}
