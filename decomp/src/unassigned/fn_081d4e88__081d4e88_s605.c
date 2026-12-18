/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081d4e88 — S605 CM4 image, flash 0x081D4E88, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081d4e88__081d4e88.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081cedb0
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   strb r0, [r3]
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08305298
 *   .word 0x14209d64  @ pool +0x1c
 *   .word 0x060086ff  @ pool +0x20
 *   .word 0x08335240  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cedb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    r0 = ext_081cedb0(a0, a1, a2, a3);
    r3 = 0x14209d64u;
    r1 = 0x060086ffu;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r0;
    r3 = r0;
    r2 = 1u;
    r0 = 0x08335240u;
    return ext_08305298(r0, r1, r2, r3);
}
