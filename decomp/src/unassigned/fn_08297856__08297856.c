/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08297856 — S705 CM4 image, flash 0x08297856, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08297856__08297856.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x48
 *   bne .L829786e_08297856
 *   ldrb r3, [r0, #1]
 *   cmp r3, #0x44
 *   bne .L829786e_08297856
 *   ldrb r0, [r0, #2]
 *   sub.w r3, r0, #0x54
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L829786e_08297856:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08297856(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    if (r3 == 0x48) {
        r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
        if (r3 == 0x44) {
            uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
            r3 = r0 - 0x54u;
            r0 = 0u - r3;
            uint32_t carry = (r3 == 0) ? 1u : 0u;
            r0 = r0 + r3 + carry;
            return r0;
        }
    }
    return 0;
}
