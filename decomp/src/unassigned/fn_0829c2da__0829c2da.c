/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (127 completed runs); extended differential: 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_0829c2da — S705 CM4 image, flash 0x0829C2DA, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_0829c2da__0829c2da.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r4, r0
 *   ldrb.w r0, [r3, #-0x3]
 *   bl ext_082ccd28
 *   mov r2, r4
 *   movs r1, #0
 *   bl ext_082cd008
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082ccd28(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082cd008(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829c2da(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;

    r3 = *(uint16_t *)(uintptr_t)r0;
    r3 += r0;
    r4 = r0;
    r0 = *(uint8_t *)((uintptr_t)r3 - 0x3);
    r0 = ext_082ccd28(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0;
    r0 = ext_082cd008(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}
