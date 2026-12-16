/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827a860 — S705 CM4 image, flash 0x0827A860, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827a860__0827a860.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movs r2, #0xc
 *   mla.w r0, r2, r0, r3
 *   ldr r3, [r0, #8]
 *   ldr r0, [r3]
 *   .L827a86c_0827a860:
 *   cbnz r0, .L827a870_0827a860
 *   .L827a86e_0827a860:
 *   bx lr
 *   .L827a870_0827a860:
 *   ldrh r3, [r0, #4]
 *   cmp r3, r1
 *   beq .L827a86e_0827a860
 *   ldr r0, [r0]
 *   b .L827a86c_0827a860
 *   .word 0x08324ea8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827a860(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x08324ea8;
    uint32_t r2 = 0xc;
    uint32_t r0 = r2 * a0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = *(uint32_t *)(uintptr_t)r3;
    for (;;) {
        if (r0 == 0) {
            return r0;
        }
        r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
        if (r3 == a1) {
            return r0;
        }
        r0 = *(uint32_t *)(uintptr_t)r0;
    }
}
