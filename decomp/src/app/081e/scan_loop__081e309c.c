/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__081e309c — S865 CM4 image, flash 0x081E309C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081e309c__081e309c.c.
 *
 * Original disassembly:
 *   cbz r1, .L81e30a6_081e309c
 *   ldr r3, [r0]
 *   ldr r0, [r0, #0xc]
 *   .L81e30a2_081e309c:
 *   subs r0, r3, r0
 *   bx lr
 *   .L81e30a6_081e309c:
 *   ldr r3, [r0, #0x1c]
 *   ldr r0, [r0, #0x28]
 *   b .L81e30a2_081e309c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__081e309c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (a1 == 0) {
        goto L81e30a6_081e309c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    goto L81e30a2_081e309c;

L81e30a6_081e309c:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);

L81e30a2_081e309c:
    return r3 - r0;
}
