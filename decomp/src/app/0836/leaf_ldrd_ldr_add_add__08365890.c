/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldrd_ldr_add_add__08365890 — S865 CM4 image, flash 0x08365890, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08365890__08365890.c.
 *
 * Original disassembly:
 *   ldrd.w r3, r2, [r0]
 *   ldr r0, [r0, #8]
 *   add r3, r2
 *   add r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrd_ldr_add_add__08365890(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);

    r3 = r3 + r2;
    r0 = r0 + r3;
    return r0;
}
