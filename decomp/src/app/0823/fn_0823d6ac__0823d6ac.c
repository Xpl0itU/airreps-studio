/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 21 seeded input cases (107 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (25 completed runs); extended differential: 21 seeded input cases (107 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_0823d6ac — S605 CM4 image, flash 0x0823D6AC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s605-regen/fn_0823d6ac__0823d6ac.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   cbz r1, .L823d6b8_0823d6ac
 *   ldr r3, [pc, #8]
 *   movs r1, #0
 *   ldr r3, [r3]
 *   bx r3
 *   .L823d6b8_0823d6ac:
 *   bx lr
 *   .word 0x14207654
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_14207654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d6ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 0)
        goto L823d6b8_0823d6ac;
    a2 = a1;
    a1 = 0;
    a3 = *(uint32_t *)(uintptr_t)0x0823d6b8;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a3);
    return ext_14207654(a0, a1, a2, a3);
L823d6b8_0823d6ac:
    return a0;
}
