/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ceef8 — S605 CM4 image, flash 0x082CEEF8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ceef8__082ceef8.c.
 *
 * Original disassembly:
 *   cmp r0, #7
 *   bhi .L82cef04_082ceef8
 *   ldr r3, [pc, #0x10]
 *   ldrb.w r0, [r3, r0, lsl #3]
 *   bx lr
 *   .L82cef04_082ceef8:
 *   subs r0, #0x1a
 *   cmp r0, #3
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .word 0x14242a88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ceef8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 7) {
        uint32_t r3 = 0x14242a88;
        a0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 3));
        return a0;
    }
    a0 -= 0x1a;
    if (a0 > 3) {
        a0 = 0;
    } else {
        a0 = 1;
    }
    return a0;
}
