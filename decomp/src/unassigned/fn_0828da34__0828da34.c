/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828da34 — S605 CM4 image, flash 0x0828DA34, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828da34__0828da34.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #3
 *   strh r3, [r0, #0x2a]
 *   mov r4, r0
 *   adds r0, #0x30
 *   bl ext_0828cb98
 *   add r2, sp, #4
 *   str r0, [sp, #4]
 *   movs r1, #9
 *   mov r0, r4
 *   bl ext_0828d7f8
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828cb98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d7f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828da34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 3;
    uint32_t r4 = a0;
    uint32_t r0;
    uint32_t slot;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x2a) = (uint16_t)r3;
    r0 = ext_0828cb98(a0 + 0x30, a1, a2, r3);
    slot = r0;
    r0 = ext_0828d7f8(r4, 9, (uint32_t)(uintptr_t)&slot, r3);
    return r0;
}
