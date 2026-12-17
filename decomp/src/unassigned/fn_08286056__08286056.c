/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08286056 — S605 CM4 image, flash 0x08286056, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08286056__08286056.c.
 *
 * Original disassembly:
 *   cbz r0, .L8286060_08286056
 *   movs r3, #0
 *   strh r3, [r0, #0xc]
 *   strh r3, [r0, #0x10]
 *   strb r3, [r0, #0x1c]
 *   .L8286060_08286056:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08286056(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    if (r0 == 0)
        goto L8286060_08286056;
    r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x1c) = (uint8_t)r3;
L8286060_08286056:
    return r0;
}
