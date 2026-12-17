/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0821ba54 — S605 CM4 image, flash 0x0821BA54, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821ba54__0821ba54.c.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   strb r3, [r2, #0xb]
 *   ldrh r3, [r1, #8]
 *   strh r3, [r2, #8]
 *   ldrb r3, [r1, #0xa]
 *   strb r3, [r2, #0xa]
 *   ldrh r3, [r1, #0xc]
 *   strh r3, [r2, #6]
 *   mov r0, r2
 *   adds r1, #1
 *   movs r2, #6
 *   b.w ext_0820efaa
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820efaa(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821ba54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0);
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xb) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 8);
    *(uint16_t *)((uint8_t *)(uintptr_t)a2 + 8) = (uint16_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0xa);
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xa) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0xc);
    *(uint16_t *)((uint8_t *)(uintptr_t)a2 + 6) = (uint16_t)r3;
    return ext_0820efaa(a2, a1 + 1, 6, r3);
}
