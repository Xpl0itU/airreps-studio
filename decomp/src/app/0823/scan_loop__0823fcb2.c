/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__0823fcb2 — S865 CM4 image, flash 0x0823FCB2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0823fcb2__0823fcb2.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   .L823fcb4_0823fcb2:
 *   cbnz r3, .L823fcb8_0823fcb2
 *   bx lr
 *   .L823fcb8_0823fcb2:
 *   ldr r3, [r3, #0x20]
 *   b .L823fcb4_0823fcb2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0823fcb2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

L823fcb4_0823fcb2:
    if (r3 != 0) {
        goto L823fcb8_0823fcb2;
    }
    return a0;

L823fcb8_0823fcb2:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
    goto L823fcb4_0823fcb2;
}
