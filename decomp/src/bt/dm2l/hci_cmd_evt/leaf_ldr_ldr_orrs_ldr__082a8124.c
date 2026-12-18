/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldr_ldr_orrs_ldr__082a8124 — S865 CM4 image, flash 0x082A8124, 22 bytes.
 * Module: bt/dm2l/hci_cmd_evt [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082a8124__082a8124.c.
 *
 * Original disassembly:
 *   ldr r2, [r0, #4]
 *   ldr r3, [r0]
 *   orrs r3, r2
 *   ldr r2, [r0, #8]
 *   orrs r3, r2
 *   ldr r2, [r0, #0xc]
 *   orrs r3, r2
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldr_orrs_ldr__082a8124(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0;

    r3 = r3 | r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    r3 = r3 | r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = r3 | r2;
    if (r3 == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
