/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 36 seeded input cases (92 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__081fb374 — S865 CM4 image, flash 0x081FB374, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081fb374__081fb374.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   .L81fb378_081fb374:
 *   sxtb r4, r3
 *   cmp r2, r4
 *   bgt .L81fb380_081fb374
 *   pop {r4, pc}
 *   .L81fb380_081fb374:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb378_081fb374
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__081fb374(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L81fb378_081fb374:
    r4 = (uint32_t)(int32_t)(int8_t)(uint8_t)r3; /* sxtb r4, r3 */
    if ((int32_t)a2 > (int32_t)r4) {
        goto L81fb380_081fb374;
    }
    return a0;

L81fb380_081fb374:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L81fb378_081fb374;
}
