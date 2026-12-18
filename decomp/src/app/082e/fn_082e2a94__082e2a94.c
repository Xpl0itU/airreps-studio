/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e2a94 — S605 CM4 image, flash 0x082E2A94, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e2a94__082e2a94.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   movs r2, #5
 *   .L82e2a98_082e2a94:
 *   subs r2, #1
 *   ands.w r2, r2, #0xff
 *   bne .L82e2aa2_082e2a94
 *   bx lr
 *   .L82e2aa2_082e2a94:
 *   strd.w r3, r3, [r3, #0x238]
 *   add.w r3, r3, #0x24c
 *   b .L82e2a98_082e2a94
 *   .word 0x040277b4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2a94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x040277b4u;
    uint32_t r2 = 5;
L82e2a98_082e2a94:
    r2 = r2 - 1;
    r2 = r2 & 0xffu;
    if (r2 != 0) goto L82e2aa2_082e2a94;
    return a0;
L82e2aa2_082e2a94:
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x238) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x23c) = r3;
    r3 = r3 + 0x24cu;
    goto L82e2a98_082e2a94;
}
