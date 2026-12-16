/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 112 seeded input cases (16 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082fda30 — S705 CM4 image, flash 0x082FDA30, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082fda30__082fda30.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   subs r1, #1
 *   movs r4, #0
 *   .L82fda36_082fda30:
 *   cmp r2, r4
 *   bne .L82fda3e_082fda30
 *   movs r0, #0
 *   b .L82fda4a_082fda30
 *   .L82fda3e_082fda30:
 *   ldrb r3, [r0, r4]
 *   adds r4, #1
 *   ldrb r5, [r1, r4]
 *   cmp r3, r5
 *   beq .L82fda36_082fda30
 *   subs r0, r3, r5
 *   .L82fda4a_082fda30:
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fda30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 - 1;
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r5;
L82fda36_082fda30:
    if (a2 != r4) {
        goto L82fda3e_082fda30;
    }
    r0 = 0;
    goto L82fda4a_082fda30;
L82fda3e_082fda30:
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r4 += 1;
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r4);
    if (r3 == r5) {
        goto L82fda36_082fda30;
    }
    r0 = r3 - r5;
L82fda4a_082fda30:
    return r0;
}
