/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 108 seeded input cases (20 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083467ac — S605 CM4 image, flash 0x083467AC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083467ac__083467ac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrh r2, [r0, #0x10]
 *   ldr.w r4, [r3, #0x104]
 *   ldr r3, [r0]
 *   lsls r2, r2, #1
 *   .L83467ba_083467ac:
 *   add r3, r2
 *   bic.w r3, r3, #0xf0000000
 *   subs r1, r3, r4
 *   lsls r1, r1, #4
 *   bmi .L83467ba_083467ac
 *   str r3, [r0]
 *   pop {r4, pc}
 *   .word 0xb0010000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083467ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x104);
    r3 = *(uint32_t *)(uintptr_t)a0;
    r2 = r2 << 1;
L83467ba_083467ac:
    r3 = r3 + r2;
    r3 = r3 & ~0xf0000000u;
    {
        uint32_t r1 = r3 - r4;
        r1 = r1 << 4;
        if ((r1 & 0x80000000u) != 0) {
            goto L83467ba_083467ac;
        }
    }
    *(uint32_t *)(uintptr_t)a0 = r3;
    return a0;
}
