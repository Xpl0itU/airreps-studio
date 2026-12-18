/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 48 seeded input cases (80 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 48 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__082b4748 — S865 CM4 image, flash 0x082B4748, 20 bytes.
 * Module: bt/dm2l/ll [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082b4748__082b4748.c.
 *
 * Original disassembly:
 *   add r2, r1
 *   subs r0, #1
 *   .L82b474c_082b4748:
 *   cmp r2, r1
 *   bne .L82b4752_082b4748
 *   bx lr
 *   .L82b4752_082b4748:
 *   ldrb.w r3, [r2, #-0x1]!
 *   strb.w r3, [r0, #1]!
 *   b .L82b474c_082b4748
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__082b4748(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2 + a1;
    uint32_t r0 = a0 - 1;
    uint32_t r3;

L82b474c_082b4748:
    if (r2 != a1) {
        goto L82b4752_082b4748;
    }
    return r0;

L82b4752_082b4748:
    r2 = r2 - 1; /* ldrb.w r3, [r2, #-0x1]! */
    r3 = *(uint8_t *)(uintptr_t)r2;
    r0 = r0 + 1; /* strb.w r3, [r0, #1]! */
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    goto L82b474c_082b4748;
}
