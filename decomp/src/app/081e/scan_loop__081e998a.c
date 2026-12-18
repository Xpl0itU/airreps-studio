/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__081e998a — S865 CM4 image, flash 0x081E998A, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081e998a__081e998a.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   movs r0, #0
 *   .L81e998e_081e998a:
 *   cbnz r3, .L81e9992_081e998a
 *   bx lr
 *   .L81e9992_081e998a:
 *   ldr r3, [r3, #8]
 *   adds r0, #1
 *   b .L81e998e_081e998a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__081e998a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r0 = 0;

L81e998e_081e998a:
    if (r3 != 0) {
        goto L81e9992_081e998a;
    }
    return r0;

L81e9992_081e998a:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r0 = r0 + 1;
    goto L81e998e_081e998a;
}
