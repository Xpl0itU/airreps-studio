/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d9a08 — S605 CM4 image, flash 0x081D9A08, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9a08__081d9a08.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb r3, [r0, #0x18]
 *   mov r4, r0
 *   cbnz r3, .L81d9a1a_081d9a08
 *   bl ext_081d99d4
 *   ldr r3, [r4, #0x14]
 *   subs r0, r3, r0
 *   .L81d9a18_081d9a08:
 *   pop {r4, pc}
 *   .L81d9a1a_081d9a08:
 *   movs r0, #0
 *   b .L81d9a18_081d9a08
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d99d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18);
    uint32_t r4 = r0;
    if (r3 != 0) {
        r0 = 0;
        return r0;
    }
    r0 = ext_081d99d4(r0, a1, a2, r3);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x14);
    r0 = r3 - r0;
    return r0;
}
