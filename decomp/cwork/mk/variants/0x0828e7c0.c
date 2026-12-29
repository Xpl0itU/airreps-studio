/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop_app_13 — S865 CM4 image, flash 0x0828E7C0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   ldrb r3, [r0, #8]
 *   cmp r3, #7
 *   bhi .L828e7d0
 *   cmp r3, #0x3f
 *   beq .L828e7d0
 *   ldrb r0, [r0, r3]
 *   lsrs r0, r0, #2
 *   bx lr
 *   .L828e7d0:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop_app_13(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r0;

    if (r3 > 7) {
        goto L828e7d0;
    }
    if (r3 == 0x3f) {
        goto L828e7d0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r0 = r0 >> 2;
    return r0;

L828e7d0:
    return 0x3f;
}
