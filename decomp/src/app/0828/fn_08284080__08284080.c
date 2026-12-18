/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08284080 — S705 CM4 image, flash 0x08284080, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08284080__08284080.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L8284094_08284080
 *   ldr r0, [r0, #0x28]
 *   cbz r0, .L8284094_08284080
 *   bl ext_08301c48
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x28]
 *   .L8284094_08284080:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08284080(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 == 0)
        goto L8284094_08284080;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x28);
    if (r0 == 0)
        goto L8284094_08284080;
    r0 = ext_08301c48(r0, a1, a2, a3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x2c) = r3;
L8284094_08284080:
    return r0;
}
