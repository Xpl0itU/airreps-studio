/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * scan_loop__082e660c — S865 CM4 image, flash 0x082E660C, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_082e660c__082e660c.c.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #8]
 *   ldrh r3, [r0, #6]
 *   cmp r2, #0x87
 *   bne .L82e6622_082e660c
 *   sub.w r0, r3, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .L82e6622_082e660c:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082e660c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
    uint32_t r0;

    if (r2 != 0x87) {
        goto L82e6622_082e660c;
    }
    r0 = r3 - 8;
    if (r0 > 1) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
L82e6622_082e660c:
    return 0;
}
