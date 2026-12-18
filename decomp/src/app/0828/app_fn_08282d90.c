/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08282d90 — S865 CM4 image, flash 0x08282D90, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08282d90__08282d90.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_08282c98
 *   cbz r0, .L8282da4_08282d90
 *   ldr r3, [r0, #0x14]
 *   orrs r3, r4
 *   str r3, [r0, #0x14]
 *   movs r0, #0
 *   .L8282da2_08282d90:
 *   pop {r4, pc}
 *   .L8282da4_08282d90:
 *   ldr r0, [pc, #0]
 *   b .L8282da2_08282d90
 *   .word 0x04000002  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08282d90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_08282c98(a0, a1, a2, a3);
    uint32_t r3;

    if (r0 == 0) {
        goto L8282da4_08282d90;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r3 = r3 | r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r3;
    r0 = 0;
    goto L8282da2_08282d90;

L8282da4_08282d90:
    r0 = 0x04000002u; /* ldr r0, [pc, #0] — literal pool value */

L8282da2_08282d90:
    return r0;
}
