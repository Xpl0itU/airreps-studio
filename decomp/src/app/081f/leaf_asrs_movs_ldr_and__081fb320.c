/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_asrs_movs_ldr_and__081fb320 — S865 CM4 image, flash 0x081FB320, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081fb320__081fb320.c.
 *
 * Original disassembly:
 *   asrs r2, r1, #5
 *   movs r3, #1
 *   ldr.w r0, [r0, r2, lsl #2]
 *   and.w r1, r1, #0x1f
 *   lsl.w r1, r3, r1
 *   ands r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_asrs_movs_ldr_and__081fb320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = (uint32_t)((int32_t)a1 >> 5);
    uint32_t r3 = 1;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r2 << 2));
    uint32_t r1 = a1 & 0x1fu;

    r1 = r3 << (r1 & 0xff);
    return r0 & r1; /* ands r0, r1 */
}
