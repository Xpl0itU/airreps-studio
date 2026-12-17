/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08286734 — S605 CM4 image, flash 0x08286734, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08286734__08286734.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L8286748_08286734
 *   ldr r0, [r0, #0x24]
 *   cbz r0, .L8286748_08286734
 *   bl ext_08306148
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x24]
 *   .L8286748_08286734:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286734(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    if (r0 == 0)
        goto L8286748_08286734;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x24);
    if (r0 == 0)
        goto L8286748_08286734;
    r0 = ext_08306148(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x24) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28) = r3;
L8286748_08286734:
    return r0;
}
