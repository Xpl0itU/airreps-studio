/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__0828e73a — S865 CM4 image, flash 0x0828E73A, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0828e73a__0828e73a.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   .L828e73c_0828e73a:
 *   adds r3, #1
 *   cmp r3, r1
 *   bhs .L828e744_0828e73a
 *   cbnz r0, .L828e746_0828e73a
 *   .L828e744_0828e73a:
 *   bx lr
 *   .L828e746_0828e73a:
 *   ldr r0, [r0]
 *   b .L828e73c_0828e73a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0828e73a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;

L828e73c_0828e73a:
    r3 = r3 + 1;
    if (r3 >= a1) {
        goto L828e744_0828e73a;
    }
    if (r0 != 0) {
        goto L828e746_0828e73a;
    }

L828e744_0828e73a:
    return r0;

L828e746_0828e73a:
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
    goto L828e73c_0828e73a;
}
