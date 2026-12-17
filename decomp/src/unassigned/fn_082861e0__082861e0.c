/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082861e0 — S605 CM4 image, flash 0x082861E0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082861e0__082861e0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L82861f4_082861e0
 *   ldr r0, [r0, #0x28]
 *   cbz r0, .L82861f4_082861e0
 *   bl ext_08306148
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x28]
 *   .L82861f4_082861e0:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082861e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    if (r0 == 0)
        goto L82861f4_082861e0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x28);
    if (r0 == 0)
        goto L82861f4_082861e0;
    r0 = ext_08306148(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x2c) = r3;
L82861f4_082861e0:
    return r0;
}
