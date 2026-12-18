/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 94 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_sub_ldr_str_ldr__081cd3d0 — S865 CM4 image, flash 0x081CD3D0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cd3d0__081cd3d0.c.
 *
 * Original disassembly:
 *   sub sp, #8
 *   ldr r3, [r0, #0xc]
 *   str r3, [sp, #4]
 *   ldr r3, [r0, #0xc]
 *   bic.w r3, r3, #1
 *   str r3, [r0, #0xc]
 *   ldr r0, [sp, #4]
 *   add sp, #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_sub_ldr_str_ldr__081cd3d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t slot = r3; /* str r3, [sp, #4] — sp-relative local slot */

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = r3 & ~1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    return slot; /* ldr r0, [sp, #4] */
}
