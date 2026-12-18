/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (127 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_08313aa6 — S705 CM4 image, flash 0x08313AA6, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_08313aa6__08313aa6.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   lsls r2, r0, #0x14
 *   cmp r3, #0xfd
 *   ldrh r1, [r0, r4]
 *   movs r2, #0xff
 *   ldrh r0, [r0, r4]
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08313aa6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r4 = 0;
    uint32_t saved_r0 = r0;

    r2 = r0 << 0x14;
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r2 = 0xff;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r0 = saved_r0;
    (void)r1;
    (void)r2;
    return r0;
}
