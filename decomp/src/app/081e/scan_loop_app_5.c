/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop_app_5 — S865 CM4 image, flash 0x081E30AC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   cbz r1, .L81e30b6
 *   ldr r3, [r0, #4]
 *   ldr r0, [r0, #0xc]
 *   .L81e30b2:
 *   subs r0, r3, r0
 *   bx lr
 *   .L81e30b6:
 *   ldr r3, [r0, #0x20]
 *   ldr r0, [r0, #0x28]
 *   b .L81e30b2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop_app_5(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (a1 == 0) {
        goto L81e30b6;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    goto L81e30b2;

L81e30b6:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);

L81e30b2:
    return r3 - r0;
}
