/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d9a04 — S705 CM4 image, flash 0x081D9A04, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9a04__081d9a04.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb r3, [r0, #0x18]
 *   mov r4, r0
 *   cbnz r3, .L81d9a16_081d9a04
 *   bl ext_081d99d0
 *   ldr r3, [r4, #0x14]
 *   subs r0, r3, r0
 *   .L81d9a14_081d9a04:
 *   pop {r4, pc}
 *   .L81d9a16_081d9a04:
 *   movs r0, #0
 *   b .L81d9a14_081d9a04
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d99d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9a04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18);
    r4 = r0;
    if (r3 != 0) {
        r0 = 0;
    } else {
        r0 = ext_081d99d0(r0, r1, r2, r3);
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x14);
        r0 = r3 - r0;
    }
    return r0;
}
