/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_ldr_ldr_add__081da7dc — S865 CM4 image, flash 0x081DA7DC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081da7dc__081da7dc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [r0, #4]
 *   ldr r3, [r0, #8]
 *   add r1, r4
 *   lsls r2, r3, #1
 *   cmp.w r1, r3, lsl #1
 *   it hs
 *   subhs r1, r1, r2
 *   str r1, [r0, #4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_ldr_ldr_add__081da7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = a1 + r4;
    uint32_t r2 = r3 << 1;

    if (r1 >= (r3 << 1)) { /* cmp.w r1, r3, lsl #1 */
        r1 = r1 - r2;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r1;
    return a0;
}
