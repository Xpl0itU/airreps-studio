/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 72 seeded input cases (56 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e4470 — S605 CM4 image, flash 0x082E4470, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e4470__082e4470.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cbz r3, .L82e4488_082e4470
 *   mov.w r3, #-0x50000000
 *   movs r2, #0
 *   str.w r2, [r3, #0x118]
 *   .L82e4480_082e4470:
 *   ldr.w r2, [r3, #0x11c]
 *   lsls r2, r2, #0x1f
 *   bmi .L82e4480_082e4470
 *   .L82e4488_082e4470:
 *   bx lr
 *   .word 0x1424153c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e4470(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1424153cu;
    uint32_t r2;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 0) goto L82e4488_082e4470;
    r3 = 0xb0000000u;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x118) = r2;
L82e4480_082e4470:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x11c);
    r2 = r2 << 31;
    if ((r2 & 0x80000000u) != 0) goto L82e4480_082e4470;
L82e4488_082e4470:
    return a0;
}
