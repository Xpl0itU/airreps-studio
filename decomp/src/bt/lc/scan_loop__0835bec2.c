/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 52 seeded input cases (76 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__0835bec2 — S865 CM4 image, flash 0x0835BEC2, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0835bec2__0835bec2.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   adds r2, r1, r0
 *   movs r3, #0
 *   .L835bec8_0835bec2:
 *   cmp r1, r2
 *   bne .L835bed4_0835bec2
 *   sdiv.w r0, r3, r0
 *   sxtb r0, r0
 *   pop {r4, pc}
 *   .L835bed4_0835bec2:
 *   ldrsb.w r4, [r1], #1
 *   add r3, r4
 *   b .L835bec8_0835bec2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0835bec2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 + a0;
    uint32_t r3 = 0;
    uint32_t r1 = a1;
    uint32_t r4;
    uint32_t r0 = a0;

L835bec8_0835bec2:
    if (r1 != r2) {
        goto L835bed4_0835bec2;
    }
    r0 = (uint32_t)((int32_t)r3 / (int32_t)r0); /* sdiv.w r0, r3, r0 */
    r0 = (uint32_t)(int32_t)(int8_t)(uint8_t)r0; /* sxtb r0, r0 */
    return r0;

L835bed4_0835bec2:
    r4 = (uint32_t)(int32_t)*(int8_t *)(uintptr_t)r1; /* ldrsb.w r4, [r1], #1 */
    r1 = r1 + 1;
    r3 = r3 + r4;
    goto L835bec8_0835bec2;
}
