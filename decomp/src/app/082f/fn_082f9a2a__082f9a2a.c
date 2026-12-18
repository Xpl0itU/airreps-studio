/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_082f9a2a — S705 CM4 image, flash 0x082F9A2A, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_082f9a2a__082f9a2a.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   mov r0, sp
 *   bl ext_082f402c
 *   ldr r3, [sp]
 *   str r3, [r4]
 *   ldr r3, [sp, #4]
 *   str r3, [r4, #4]
 *   movs r0, #0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f402c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9a2a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t stack[2] = {a0, a1};
    (void)ext_082f402c((uint32_t)(uintptr_t)stack, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = stack[0];
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = stack[1];
    return 0;
}
