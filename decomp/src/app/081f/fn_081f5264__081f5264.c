/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 4/4 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081f5264 — S605 CM4 image, flash 0x081F5264, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s605-regen/fn_081f5264__081f5264.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L81f527e_081f5264
 *   ldr r1, [r0, #4]
 *   ldrb r0, [r0, #2]
 *   bl ext_081f5070
 *   ldr r0, [r4, #4]
 *   cbz r0, .L81f527e_081f5264
 *   bl ext_081ed144
 *   movs r3, #0
 *   str r3, [r4, #4]
 *   .L81f527e_081f5264:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed144(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f5070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;

    r4 = r0;
    if (r0 == 0) {
        goto L81f527e_081f5264;
    }
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 2);
    r0 = ext_081f5070(r0, r1, r2, r3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    if (r0 == 0) {
        goto L81f527e_081f5264;
    }
    r0 = ext_081ed144(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
L81f527e_081f5264:
    return r0;
}
