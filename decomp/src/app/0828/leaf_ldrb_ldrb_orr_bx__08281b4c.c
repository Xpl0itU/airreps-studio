/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldrb_ldrb_orr_bx__08281b4c — S865 CM4 image, flash 0x08281B4C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08281b4c__08281b4c.c.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #1]
 *   ldrb r0, [r0]
 *   orr.w r0, r0, r2, lsl #8
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_ldrb_orr_bx__08281b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0);

    r0 = r0 | (r2 << 8);
    return r0;
}
