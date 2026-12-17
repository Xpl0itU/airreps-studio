/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08260cf8 — S605 CM4 image, flash 0x08260CF8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08260cf8__08260cf8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #0
 *   bx lr
 *   .word 0x1423ffac  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08260cf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ffacu;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 != 0) {
        return 3;
    }
    return 0;
}
