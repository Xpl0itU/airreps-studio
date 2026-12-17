/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082e43b0 — S605 CM4 image, flash 0x082E43B0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e43b0__082e43b0.c.
 *
 * Original disassembly:
 *   cbz r0, .L82e43bc_082e43b0
 *   ldrb r0, [r1, #5]
 *   lsrs r0, r0, #6
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L82e43bc_082e43b0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e43b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;
    uint32_t carry;
    if (a0 == 0) return a0;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);
    r0 = r0 >> 6;
    r3 = r0 - 1;
    carry = ((uint32_t)0 >= r3) ? 1u : 0u;
    r0 = (uint32_t)(0u - r3) + r3 + carry;
    return r0;
}
