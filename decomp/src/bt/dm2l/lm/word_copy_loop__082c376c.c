/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 57 seeded input cases (71 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 57 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__082c376c — S865 CM4 image, flash 0x082C376C, 20 bytes.
 * Module: bt/dm2l/lm [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082c376c__082c376c.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82c3770_082c376c:
 *   cmp r2, r1
 *   bne .L82c3776_082c376c
 *   bx lr
 *   .L82c3776_082c376c:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82c3770_082c376c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__082c376c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    uint32_t r3;

L82c3770_082c376c:
    if (r2 != a1) {
        goto L82c3776_082c376c;
    }
    return r0;

L82c3776_082c376c:
    r2 = r2 - 1; /* ldrb.w r3, [r2, #-0x1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1; /* strb.w r3, [r0, #1]! */
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82c3770_082c376c;
}
