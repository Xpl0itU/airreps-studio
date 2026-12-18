/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 4/4 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_081dba80 — S705 CM4 image, flash 0x081DBA80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_081dba80__081dba80.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r2, r0, #0xc
 *   ldr r3, [r4, #0x34]
 *   orr.w r0, r2, r0, lsl #8
 *   cbz r1, .L81dba96_081dba80
 *   orrs r3, r0
 *   .L81dba92_081dba80:
 *   str r3, [r4, #0x34]
 *   pop {r4, pc}
 *   .L81dba96_081dba80:
 *   bic.w r3, r3, r0
 *   b .L81dba92_081dba80
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dba80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = 0x14206d88u;
    uint32_t r2;
    uint32_t r0;

    r4 = *(uint32_t *)(uintptr_t)r3;
    r2 = a0 << 12;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34);
    r0 = r2 | (a0 << 8);
    if (a1 == 0) {
        r3 = r3 & ~r0;
    } else {
        r3 = r3 | r0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34) = r3;
    return r0;
}
