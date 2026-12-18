/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 48 seeded input cases (80 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * fill_loop__082454c8 — S865 CM4 image, flash 0x082454C8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082454c8__082454c8.c.
 *
 * Original disassembly:
 *   cbz r0, .L82454d4_082454c8
 *   add r1, r0
 *   mov r3, r0
 *   movs r2, #0
 *   .L82454d0_082454c8:
 *   cmp r3, r1
 *   bne .L82454d6_082454c8
 *   .L82454d4_082454c8:
 *   bx lr
 *   .L82454d6_082454c8:
 *   strb.w r2, [r3], #1
 *   b .L82454d0_082454c8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fill_loop__082454c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    if (a0 == 0) {
        goto L82454d4_082454c8;
    }
    r1 = a1 + a0;
    r3 = a0;
    r2 = 0;

L82454d0_082454c8:
    if (r3 != r1) {
        goto L82454d6_082454c8;
    }

L82454d4_082454c8:
    return a0;

L82454d6_082454c8:
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2; /* strb.w r2, [r3], #1 */
    r3 = r3 + 1;
    goto L82454d0_082454c8;
}
