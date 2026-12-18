/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 38 seeded input cases (90 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__081fb302 — S865 CM4 image, flash 0x081FB302, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081fb302__081fb302.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   mov r2, r3
 *   .L81fb308_081fb302:
 *   sxtb r4, r3
 *   cmp r1, r4
 *   bgt .L81fb316_081fb302
 *   clz.w r0, r2
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 *   .L81fb316_081fb302:
 *   ldr.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   orrs r2, r4
 *   b .L81fb308_081fb302
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__081fb302(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;
    uint32_t r2 = r3;
    uint32_t r4;
    uint32_t n;
    uint32_t bit;

L81fb308_081fb302:
    r4 = (uint32_t)(int32_t)(int8_t)(uint8_t)r3; /* sxtb r4, r3 */
    if ((int32_t)a1 > (int32_t)r4) {
        goto L81fb316_081fb302;
    }
    /* clz.w r0, r2 — count leading zeros */
    n = 0;
    bit = 0x80000000u;
    while (bit != 0 && (r2 & bit) == 0) {
        n = n + 1;
        bit = bit >> 1;
    }
    return n >> 5; /* lsrs r0, r0, #5 */

L81fb316_081fb302:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + (r3 << 2));
    r3 = r3 + 1;
    r2 = r2 | r4;
    goto L81fb308_081fb302;
}
