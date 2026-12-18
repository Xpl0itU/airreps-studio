/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * field8_store_off4__082d3aa4 — S865 CM4 image, flash 0x082D3AA4, 10 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d3aa4__082d3aa4.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #4]
 *   bfc.w r3, #0, #1
 *   strb r3, [r0, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off4__082d3aa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);

    r3 = r3 & ~1u; /* bfc.w r3, #0, #1 — clear bit 0 */
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    return a0;
}
