/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 55 seeded input cases (73 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__082e8ab2 — S865 CM4 image, flash 0x082E8AB2, 22 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082e8ab2__082e8ab2.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   .L82e8ab6_082e8ab2:
 *   cmp r3, r2
 *   blt .L82e8abc_082e8ab2
 *   pop {r4, pc}
 *   .L82e8abc_082e8ab2:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L82e8ab6_082e8ab2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__082e8ab2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L82e8ab6_082e8ab2:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L82e8abc_082e8ab2;
    }
    return a0;

L82e8abc_082e8ab2:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L82e8ab6_082e8ab2;
}
