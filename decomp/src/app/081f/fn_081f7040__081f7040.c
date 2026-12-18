/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 5/5 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081f7040 — S705 CM4 image, flash 0x081F7040, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081f7040__081f7040.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   ldr r4, [r5]
 *   cbnz r4, .L81f705a_081f7040
 *   movs r0, #0xcc
 *   bl ext_081ed0e8
 *   str r0, [r5]
 *   cbz r0, .L81f705c_081f7040
 *   movs r2, #0xcc
 *   mov r1, r4
 *   bl ext_08262838
 *   .L81f705a_081f7040:
 *   movs r0, #1
 *   .L81f705c_081f7040:
 *   pop {r3, r4, r5, pc}
 *   .word 0x142316cc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7040(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x142316cc;
    if (r4 != 0) {
        return 1;
    }
    uint32_t r0 = ext_081ed0e8(0xcc, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x142316cc = r0;
    if (r0 == 0) {
        return r0;
    }
    ext_08262838(r0, r4, 0xcc, a3);
    return 1;
}
