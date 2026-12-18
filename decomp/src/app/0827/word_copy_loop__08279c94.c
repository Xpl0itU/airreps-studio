/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__08279c94 — S865 CM4 image, flash 0x08279C94, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08279c94__08279c94.c.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L8279cac_08279c94
 *   movs r0, #0
 *   .L8279c9a_08279c94:
 *   cbz r0, .L8279c9e_08279c94
 *   bx lr
 *   .L8279c9e_08279c94:
 *   ldrb.w r3, [r2, #0x37]
 *   adds r3, #1
 *   uxtb r0, r3
 *   strb.w r0, [r2, #0x37]
 *   b .L8279c9a_08279c94
 *   .L8279cac_08279c94:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08279c94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = a0;
    uint32_t r3;

    if (a0 == 0) {
        goto L8279cac_08279c94;
    }
    r0 = 0;

L8279c9a_08279c94:
    if (r0 == 0) {
        goto L8279c9e_08279c94;
    }
    return r0;

L8279c9e_08279c94:
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37);
    r3 = r3 + 1;
    r0 = r3 & 0xffu; /* uxtb r0, r3 */
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37) = (uint8_t)r0;
    goto L8279c9a_08279c94;

L8279cac_08279c94:
    return r0;
}
