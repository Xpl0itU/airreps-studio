/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__082b02d4 — S865 CM4 image, flash 0x082B02D4, 28 bytes.
 * Module: bt/dm2l/ll [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082b02d4__082b02d4.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0x54
 *   .L82b02d8_082b02d4:
 *   cmp r3, #5
 *   bne .L82b02e0_082b02d4
 *   movs r0, #0
 *   bx lr
 *   .L82b02e0_082b02d4:
 *   mul.w r1, r2, r3
 *   adds r3, #1
 *   ldrb r1, [r0, r1]
 *   lsls r1, r1, #0x1e
 *   bpl .L82b02d8_082b02d4
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082b02d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0x54;
    uint32_t r0 = a0;
    uint32_t r1;

L82b02d8_082b02d4:
    if (r3 != 5) {
        goto L82b02e0_082b02d4;
    }
    return 0;

L82b02e0_082b02d4:
    r1 = r2 * r3; /* mul.w r1, r2, r3 */
    r3 = r3 + 1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r1);
    r1 = r1 << 0x1e;
    if ((int32_t)r1 >= 0) {
        goto L82b02d8_082b02d4;
    }
    return 1;
}
