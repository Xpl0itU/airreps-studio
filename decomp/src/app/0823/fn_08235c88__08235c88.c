/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08235c88 — S705 CM4 image, flash 0x08235C88, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235c88__08235c88.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r3, r4, [r0, #0xc]
 *   cmp r3, r4
 *   it lt
 *   ldrlt r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   subs r3, r3, r4
 *   add r4, r0
 *   str r4, [r1]
 *   str r3, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235c88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    if ((int32_t)r3 < (int32_t)r4) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    }
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r3 = r3 - r4;
    r4 = r4 + r0;
    *(uint32_t *)(uintptr_t)a1 = r4;
    *(uint32_t *)(uintptr_t)a2 = r3;
    return r0;
}
