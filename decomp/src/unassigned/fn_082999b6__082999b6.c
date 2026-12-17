/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082999b6 — S605 CM4 image, flash 0x082999B6, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082999b6__082999b6.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x48
 *   bne .L82999ce_082999b6
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0x44
 *   bne .L82999ce_082999b6
 *   ldrb r0, [r0, #2]
 *   sub.w r3, r0, #0x54
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L82999ce_082999b6:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082999b6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r0;
    if (r3 != 0x48u) {
        return 0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    if (r3 != 0x44u) {
        return 0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 2);
    r3 = r0 - 0x54u;
    uint32_t r0_rsb = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0_rsb + r3 + carry;
    return r0;
}
