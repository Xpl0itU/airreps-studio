/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 60 seeded input cases (68 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__082ed6ae — S865 CM4 image, flash 0x082ED6AE, 30 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082ed6ae__082ed6ae.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r0
 *   movs r0, #0
 *   mov r3, r0
 *   .L82ed6b6_082ed6ae:
 *   cmp r3, r2
 *   blt .L82ed6bc_082ed6ae
 *   pop {r4, r5, r6, pc}
 *   .L82ed6bc_082ed6ae:
 *   ldrh.w r6, [r4, r3, lsl #1]
 *   ldrh.w r5, [r1, r3, lsl #1]
 *   adds r3, #1
 *   smlabb.w r0, r6, r5, r0
 *   b .L82ed6b6_082ed6ae
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082ed6ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = 0;
    uint32_t r3 = 0;
    uint32_t r6;
    uint32_t r5;

L82ed6b6_082ed6ae:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L82ed6bc_082ed6ae;
    }
    return r0;

L82ed6bc_082ed6ae:
    r6 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + (r3 << 1));
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
    r3 = r3 + 1;
    /* smlabb.w r0, r6, r5, r0 — signed 16x16 into 32, then add */
    r0 = (uint32_t)((int32_t)(int16_t)(uint16_t)r6 * (int32_t)(int16_t)(uint16_t)r5) + r0;
    goto L82ed6b6_082ed6ae;
}
