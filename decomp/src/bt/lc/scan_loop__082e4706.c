/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 34 seeded input cases (94 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__082e4706 — S865 CM4 image, flash 0x082E4706, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082e4706__082e4706.c.
 *
 * Original disassembly:
 *   ldr r3, [r1, #0x44]
 *   cbz r3, .L82e4718_082e4706
 *   mov r2, r3
 *   .L82e470c_082e4706:
 *   cmp r2, r0
 *   beq .L82e471c_082e4706
 *   ldr.w r2, [r2, #0x238]
 *   cmp r3, r2
 *   bne .L82e470c_082e4706
 *   .L82e4718_082e4706:
 *   movs r0, #0
 *   bx lr
 *   .L82e471c_082e4706:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082e4706(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x44);
    uint32_t r2;

    if (r3 == 0) {
        goto L82e4718_082e4706;
    }
    r2 = r3;

L82e470c_082e4706:
    if (r2 == a0) {
        goto L82e471c_082e4706;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x238);
    if (r3 != r2) {
        goto L82e470c_082e4706;
    }

L82e4718_082e4706:
    return 0;

L82e471c_082e4706:
    return 1;
}
