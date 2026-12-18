/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_08252838 — S705 CM4 image, flash 0x08252838, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_08252838__08252838.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldr r3, [pc, #0xc]
 *   strb r4, [r3]
 *   pop {r4, pc}
 *   .word 0x060b0fe7
 *   .word 0x08330d40
 *   .word 0x1423ab90
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08252838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a0;
    uint32_t r1 = 0x060b0fe7u;
    uint32_t r0 = 0x08330d40u;
    uint32_t r2 = 1u;

    r0 = ext_08302348(r0, r1, r2, r3);
    r3 = 0x1423ab90u;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    return r0;
}
